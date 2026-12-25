#include "src/HOI4World/States/MajorCultures.h"
#include <cstdint>



namespace
{

constexpr double kMajorCultureShare = 0.25;

} // namespace



std::set<std::string> HoI4::DetermineMajorCultures(const std::set<int>& source_province_numbers,
	 const std::map<int, std::shared_ptr<Vic2::Province>>& source_provinces)
{
	int64_t total_population = 0;
	std::map<std::string, int64_t> population_by_culture;
	for (const auto& province_number: source_province_numbers)
	{
		const auto& province = source_provinces.find(province_number);
		if (province == source_provinces.end())
		{
			continue;
		}
		for (const auto& [culture, population]: province->second->getPopulationByCulture())
		{
			population_by_culture[culture] += population;
			total_population += population;
		}
	}

	std::set<std::string> major_cultures;
	if (total_population <= 0)
	{
		return major_cultures;
	}
	for (const auto& [culture, population]: population_by_culture)
	{
		if (static_cast<double>(population) / static_cast<double>(total_population) >= kMajorCultureShare)
		{
			major_cultures.insert(culture);
		}
	}

	return major_cultures;
}
