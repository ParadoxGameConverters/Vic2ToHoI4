#include "src/HOI4World/Sounds/CultureVoicesMapper.h"
#include <algorithm>
#include <iterator>



namespace
{

void addVoices(const std::vector<std::string>& newVoices, std::vector<std::string>& voices)
{
	std::ranges::copy_if(newVoices, std::back_inserter(voices), [&voices](const std::string& voice) {
		return std::ranges::find(voices, voice) == voices.end();
	});
}

} // namespace



HoI4::CultureVoicesMapper::CultureVoicesMapper(const std::vector<CultureVoicesLink>& links)
{
	for (const auto& link: links)
	{
		for (const auto& culture: link.cultures)
		{
			addVoices(link.voices, cultures_to_voices_[culture]);
		}
		for (const auto& cultureGroup: link.cultureGroups)
		{
			addVoices(link.voices, culture_groups_to_voices_[cultureGroup]);
		}
	}
}


std::vector<std::string> HoI4::CultureVoicesMapper::getVoices(const std::string& culture,
	 const std::string& cultureGroup) const
{
	if (const auto voices = cultures_to_voices_.find(culture);
		 voices != cultures_to_voices_.end() && !voices->second.empty())
	{
		return voices->second;
	}
	if (const auto voices = culture_groups_to_voices_.find(cultureGroup); voices != culture_groups_to_voices_.end())
	{
		return voices->second;
	}

	return {};
}
