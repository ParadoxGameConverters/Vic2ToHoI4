#include "src/HOI4World/Decisions/UnionDecisions.h"
#include "src/HOI4World/Decisions/DecisionsInCategory.h"
#include <sstream>



namespace
{

constexpr int kUnionStatesNumerator = 3;
constexpr int kUnionStatesDenominator = 4;


void outputMajorCultureFlags(std::ostream& output, const HoI4::UnionCountry& union_country, const std::string& indent)
{
	for (const auto& culture: union_country.GetCultures())
	{
		output << indent << "has_state_flag = major_culture_" << culture << "_flag\n";
	}
}


void outputVisible(std::ostream& output, const HoI4::UnionCountry& union_country)
{
	output << "\tvisible = {\n";
	output << "\t\t\tOR = {\n";
	for (const auto& culture: union_country.GetCultures())
	{
		output << "\t\t\t\thas_idea = culture_" << culture << "\n";
	}
	output << "\t\t\t}\n";
	output << "\t\t\tNOT = { has_cosmetic_tag = " << union_country.GetTag() << " }\n";
	output << "\t\t}\n";
}


int getNeededStates(const std::set<int>& union_states)
{
	return (static_cast<int>(union_states.size()) * kUnionStatesNumerator + kUnionStatesDenominator - 1) /
			 kUnionStatesDenominator;
}


void outputAvailable(std::ostream& output,
	 const HoI4::UnionCountry& union_country,
	 const std::set<int>& union_states,
	 bool hoi4_tag_exists)
{
	output << "\tavailable = {\n";
	output << "\t\t\tNOT = {\n";
	output << "\t\t\t\tany_other_country = { has_cosmetic_tag = " << union_country.GetTag() << " }\n";
	output << "\t\t\t}\n";
	if (hoi4_tag_exists)
	{
		output << "\t\t\t" << union_country.GetHoI4Tag() << " = { exists = no }\n";
	}
	output << "\t\t\tcustom_trigger_tooltip = {\n";
	output << "\t\t\t\ttooltip = form_union_states_tt\n";
	output << "\t\t\t\tcount_triggers = {\n";
	output << "\t\t\t\t\tamount = " << getNeededStates(union_states) << "\n";
	for (const auto& state_id: union_states)
	{
		output << "\t\t\t\t\t" << state_id << " = { is_controlled_by = ROOT }\n";
	}
	output << "\t\t\t\t}\n";
	output << "\t\t\t}\n";
	output << "\t\t}\n";
}


void outputHighlightStates(std::ostream& output, const HoI4::UnionCountry& union_country)
{
	output << "\thighlight_states = {\n";
	output << "\t\t\thighlight_states_trigger = {\n";
	output << "\t\t\t\tOR = {\n";
	outputMajorCultureFlags(output, union_country, "\t\t\t\t\t");
	output << "\t\t\t\t}\n";
	output << "\t\t\t}\n";
	output << "\t\t}\n";
}


void outputCompleteEffect(std::ostream& output, const HoI4::UnionCountry& union_country)
{
	output << "\tcomplete_effect = {\n";
	output << "\t\t\tset_cosmetic_tag = " << union_country.GetTag() << "\n";
	output << "\t\t\tevery_state = {\n";
	output << "\t\t\t\tlimit = {\n";
	output << "\t\t\t\t\tOR = {\n";
	outputMajorCultureFlags(output, union_country, "\t\t\t\t\t\t");
	output << "\t\t\t\t\t}\n";
	output << "\t\t\t\t}\n";
	output << "\t\t\t\tadd_core_of = ROOT\n";
	output << "\t\t\t}\n";
	output << "\t\t}\n";
}

} // namespace



void HoI4::UnionDecisions::updateDecisions(const std::vector<UnionCountry>& union_countries,
	 const std::map<int, State>& states,
	 const std::set<std::string>& existing_tags)
{
	std::stringstream empty_category;
	empty_category << "= {}";
	DecisionsInCategory formable_nations("formable_nations", empty_category);

	for (const auto& union_country: union_countries)
	{
		if (union_country.GetCultures().empty())
		{
			continue;
		}
		const auto union_states = GetUnionStates(union_country, states);
		if (union_states.empty())
		{
			continue;
		}

		auto union_decision =
			 CreateUnionDecision(union_country, union_states, existing_tags.contains(union_country.GetHoI4Tag()));
		formable_nations.addDecision(union_decision);
	}

	if (!formable_nations.getDecisions().empty())
	{
		decisions.push_back(formable_nations);
	}
}


std::set<int> HoI4::GetUnionStates(const UnionCountry& union_country, const std::map<int, State>& states)
{
	std::set<int> union_states;
	for (const auto& [state_id, state]: states)
	{
		for (const auto& major_culture: state.getMajorCultures())
		{
			if (union_country.GetCultures().contains(major_culture))
			{
				union_states.insert(state_id);
				break;
			}
		}
	}

	return union_states;
}


HoI4::decision HoI4::CreateUnionDecision(const UnionCountry& union_country,
	 const std::set<int>& union_states,
	 bool hoi4_tag_exists)
{
	std::stringstream input;
	input << "= {\n";
	input << "\ticon = generic_nationalism\n";
	if (hoi4_tag_exists)
	{
		input << "\tallowed = {\n";
		input << "\t\t\tNOT = { original_tag = " << union_country.GetHoI4Tag() << " }\n";
		input << "\t\t}\n";
	}
	outputVisible(input, union_country);
	outputAvailable(input, union_country, union_states, hoi4_tag_exists);
	outputHighlightStates(input, union_country);
	input << "\tfire_only_once = yes\n";
	input << "\tcost = 50\n";
	outputCompleteEffect(input, union_country);
	input << "\tai_will_do = {\n";
	input << "\t\t\tbase = 10\n";
	input << "\t\t}\n";
	input << "}";

	return {"form_" + union_country.GetTag(), input};
}
