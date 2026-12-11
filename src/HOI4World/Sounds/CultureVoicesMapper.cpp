#include "src/HOI4World/Sounds/CultureVoicesMapper.h"
#include <algorithm>
#include <iterator>



std::vector<std::string> HoI4::CultureVoicesMapper::getVoices(const std::string& culture,
	 const std::string& cultureGroup) const
{
	std::vector<std::string> voices;
	const auto addVoices = [&voices](const CultureVoicesLink& link) {
		std::ranges::copy_if(link.voices, std::back_inserter(voices), [&voices](const std::string& voice) {
			return std::ranges::find(voices, voice) == voices.end();
		});
	};

	for (const auto& link: links)
	{
		if (link.cultures.contains(culture))
		{
			addVoices(link);
		}
	}
	if (!voices.empty())
	{
		return voices;
	}

	for (const auto& link: links)
	{
		if (link.cultureGroups.contains(cultureGroup))
		{
			addVoices(link);
		}
	}

	return voices;
}
