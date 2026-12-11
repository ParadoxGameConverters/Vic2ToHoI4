#include "src/HOI4World/Sounds/CultureVoicesMapperFactory.h"
#include "external/common_items/ParserHelpers.h"
#include <utility>



HoI4::CultureVoicesMapper::Factory::Factory()
{
	linkParser.registerKeyword("voices", [this](std::istream& theStream) {
		link.voices = commonItems::getStrings(theStream);
	});
	linkParser.registerKeyword("cultures", [this](std::istream& theStream) {
		for (const auto& culture: commonItems::getStrings(theStream))
		{
			link.cultures.insert(culture);
		}
	});
	linkParser.registerKeyword("culture_groups", [this](std::istream& theStream) {
		for (const auto& cultureGroup: commonItems::getStrings(theStream))
		{
			link.cultureGroups.insert(cultureGroup);
		}
	});

	registerKeyword("link", [this](std::istream& theStream) {
		link = CultureVoicesLink{};
		linkParser.parseStream(theStream);
		links.push_back(link);
	});
}


std::unique_ptr<HoI4::CultureVoicesMapper> HoI4::CultureVoicesMapper::Factory::getMapper()
{
	links.clear();
	parseFile(std::filesystem::path("Configurables/Sounds/CultureToVoiceMappings.txt"));

	return std::make_unique<CultureVoicesMapper>(std::exchange(links, {}));
}
