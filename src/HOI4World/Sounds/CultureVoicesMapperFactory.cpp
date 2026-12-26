#include "src/HOI4World/Sounds/CultureVoicesMapperFactory.h"
#include "external/common_items/ParserHelpers.h"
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



HoI4::CultureVoicesMapper::Factory::Factory()
{
	linkParser.registerKeyword("voices", [this](std::istream& theStream) {
		link_voices_ = commonItems::getStrings(theStream);
	});
	linkParser.registerKeyword("cultures", [this](std::istream& theStream) {
		link_cultures_ = commonItems::getStrings(theStream);
	});
	linkParser.registerKeyword("culture_groups", [this](std::istream& theStream) {
		link_culture_groups_ = commonItems::getStrings(theStream);
	});

	registerKeyword("link", [this](std::istream& theStream) {
		link_voices_.clear();
		link_cultures_.clear();
		link_culture_groups_.clear();
		linkParser.parseStream(theStream);
		if (link_voices_.empty())
		{
			return;
		}

		for (const auto& culture: link_cultures_)
		{
			addVoices(link_voices_, cultures_to_voices_[culture]);
		}
		for (const auto& cultureGroup: link_culture_groups_)
		{
			addVoices(link_voices_, culture_groups_to_voices_[cultureGroup]);
		}
	});
}


std::unique_ptr<HoI4::CultureVoicesMapper> HoI4::CultureVoicesMapper::Factory::getMapper()
{
	cultures_to_voices_.clear();
	culture_groups_to_voices_.clear();
	parseFile(std::filesystem::path("Configurables/Sounds/CultureToVoiceMappings.txt"));

	return std::make_unique<CultureVoicesMapper>(cultures_to_voices_, culture_groups_to_voices_);
}
