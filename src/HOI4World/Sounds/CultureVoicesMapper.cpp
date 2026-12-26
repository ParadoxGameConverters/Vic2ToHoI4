#include "src/HOI4World/Sounds/CultureVoicesMapper.h"



std::vector<std::string> HoI4::CultureVoicesMapper::getVoices(const std::string& culture,
	 const std::string& cultureGroup) const
{
	if (const auto voices = cultures_to_voices_.find(culture); voices != cultures_to_voices_.end())
	{
		return voices->second;
	}
	if (const auto voices = culture_groups_to_voices_.find(cultureGroup); voices != culture_groups_to_voices_.end())
	{
		return voices->second;
	}

	return {};
}
