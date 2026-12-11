#include "src/HOI4World/States/StateResources.h"
#include <algorithm>
#include <cmath>
#include <numeric>
#include <ranges>
#include <vector>



namespace
{

// Rounds the amounts to whole numbers that add up to the total: all amounts are rounded down, and what is left of the
// total goes to the amounts that lost the most, one each.
std::vector<int> RoundKeepingTotal(const std::vector<double>& amounts, int total)
{
	std::vector<int> rounded_amounts;
	rounded_amounts.reserve(amounts.size());
	std::vector<std::pair<double, size_t>> remainders;
	remainders.reserve(amounts.size());
	for (size_t i = 0; i < amounts.size(); ++i)
	{
		// the small addition keeps an amount like 4.9999999 from losing a whole unit to how fractions are stored
		const double rounded_down = std::floor(amounts[i] + 1e-9);
		rounded_amounts.push_back(static_cast<int>(rounded_down));
		remainders.emplace_back(amounts[i] - rounded_down, i);
	}
	std::ranges::stable_sort(remainders, [](const auto& a, const auto& b) {
		return a.first > b.first;
	});

	int remaining = total - std::accumulate(rounded_amounts.begin(), rounded_amounts.end(), 0);
	for (const auto& index: remainders | std::views::values)
	{
		if (remaining <= 0)
		{
			break;
		}
		++rounded_amounts[index];
		--remaining;
	}

	return rounded_amounts;
}


std::map<int, int> CountProvincesInStates(const HoI4::DefaultState& default_state,
	 const std::map<int, int>& province_to_state_id_map)
{
	std::map<int, int> provinces_in_states;
	for (const int province: default_state.getProvinces())
	{
		if (const auto state_id = province_to_state_id_map.find(province); state_id != province_to_state_id_map.end())
		{
			++provinces_in_states[state_id->second];
		}
	}

	return provinces_in_states;
}


// Splits the amount of a resource between states by their shares, and adds what each gets to its resources
void GiveResourceToStates(const std::string& resource,
	 int amount,
	 const std::map<int, double>& shares_of_states,
	 HoI4::StateResources& state_resources)
{
	double total_of_shares = 0.0;
	for (const double share: shares_of_states | std::views::values)
	{
		total_of_shares += share;
	}
	if (total_of_shares <= 0.0)
	{
		return;
	}

	std::vector<double> amounts;
	amounts.reserve(shares_of_states.size());
	for (const double share: shares_of_states | std::views::values)
	{
		amounts.push_back(amount * share / total_of_shares);
	}
	const std::vector<int> rounded_amounts = RoundKeepingTotal(amounts, amount);

	size_t i = 0;
	for (const int state_id: shares_of_states | std::views::keys)
	{
		if (rounded_amounts[i] > 0)
		{
			state_resources[state_id][resource] += rounded_amounts[i];
		}
		++i;
	}
}

} // namespace


HoI4::StateResources HoI4::DistributeDefaultResources(const std::map<int, DefaultState>& default_states,
	 const std::map<int, int>& province_to_state_id_map)
{
	StateResources state_resources;

	for (const auto& default_state: default_states | std::views::values)
	{
		std::map<int, double> shares_of_states;
		for (const auto& [state_id, provinces_in_state]: CountProvincesInStates(default_state, province_to_state_id_map))
		{
			shares_of_states.emplace(state_id, provinces_in_state);
		}

		for (const auto& [resource, amount]: default_state.GetResources())
		{
			GiveResourceToStates(resource, static_cast<int>(std::lround(amount)), shares_of_states, state_resources);
		}
	}

	return state_resources;
}


HoI4::StateResources HoI4::DistributeScaledResources(const std::map<int, DefaultState>& default_states,
	 const std::map<int, int>& province_to_state_id_map,
	 const std::map<int, double>& state_weights)
{
	// the shares of the states in each default state, and how much of each resource the weights leave a default state
	std::map<int, std::map<int, double>> shares_in_default_states;
	std::map<std::string, std::map<int, double>> weighted_amounts;
	std::map<std::string, double> default_totals;
	for (const auto& [default_state_id, default_state]: default_states)
	{
		int num_provinces = 0;
		double total_of_shares = 0.0;
		std::map<int, double> shares_of_states;
		for (const auto& [state_id, provinces_in_state]: CountProvincesInStates(default_state, province_to_state_id_map))
		{
			double weight = 1.0;
			if (const auto state_weight = state_weights.find(state_id); state_weight != state_weights.end())
			{
				weight = state_weight->second;
			}
			shares_of_states.emplace(state_id, provinces_in_state * weight);
			num_provinces += provinces_in_state;
			total_of_shares += provinces_in_state * weight;
		}

		for (const auto& [resource, amount]: default_state.GetResources())
		{
			default_totals[resource] += amount;
			if (num_provinces > 0)
			{
				weighted_amounts[resource].emplace(default_state_id, amount * total_of_shares / num_provinces);
			}
		}
		shares_in_default_states.emplace(default_state_id, std::move(shares_of_states));
	}

	StateResources state_resources;
	for (const auto& [resource, amounts_in_default_states]: weighted_amounts)
	{
		double total_of_amounts = 0.0;
		for (const double amount: amounts_in_default_states | std::views::values)
		{
			total_of_amounts += amount;
		}
		if (total_of_amounts <= 0.0)
		{
			continue;
		}

		const double default_total = default_totals.at(resource);
		std::vector<double> scaled_amounts;
		scaled_amounts.reserve(amounts_in_default_states.size());
		for (const double amount: amounts_in_default_states | std::views::values)
		{
			scaled_amounts.push_back(amount * default_total / total_of_amounts);
		}
		const std::vector<int> rounded_amounts =
			 RoundKeepingTotal(scaled_amounts, static_cast<int>(std::lround(default_total)));

		size_t i = 0;
		for (const int default_state_id: amounts_in_default_states | std::views::keys)
		{
			GiveResourceToStates(resource,
				 rounded_amounts[i],
				 shares_in_default_states.at(default_state_id),
				 state_resources);
			++i;
		}
	}

	return state_resources;
}
