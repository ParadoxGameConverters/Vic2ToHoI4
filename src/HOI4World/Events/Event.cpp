#include "src/HOI4World/Events/Event.h"
#include "external/common_items/CommonRegexes.h"
#include "external/common_items/ParserHelpers.h"
#include <sstream>



HoI4::Event::Event(const std::string& _type, std::istream& theStream): type(_type)
{
	registerKeyword("id", [this](std::istream& theStream) {
		const commonItems::singleString idString(theStream);
		id = idString.getString();
	});
	registerKeyword("title", [this](std::istream& theStream) {
		const commonItems::stringOfItem titleItem(theStream);
		const std::string titleString = titleItem.getString();
		if (titleString.find('{') != std::string::npos)
		{
			conditionalTitles.push_back(titleString);
			return;
		}

		std::stringstream titleStream(titleString);
		title = commonItems::getString(titleStream);
	});
	registerKeyword("desc", [this](std::istream& theStream) {
		const commonItems::stringOfItem descriptionString(theStream);
		descriptions.push_back(descriptionString.getString());
	});
	registerKeyword("picture", [this](std::istream& theStream) {
		const commonItems::singleString pictureString(theStream);
		picture = pictureString.getString();
	});
	registerKeyword("major", [this](std::istream& theStream) {
		const commonItems::singleString majorString(theStream);
		majorEvent = (majorString.getString() == "yes");
	});
	registerKeyword("is_triggered_only", [this](std::istream& theStream) {
		const commonItems::singleString triggeredString(theStream);
		triggeredOnly = (triggeredString.getString() == "yes");
	});
	registerKeyword("hidden", [this](std::istream& theStream) {
		const commonItems::singleString hiddenString(theStream);
		hidden = (hiddenString.getString() == "yes");
	});
	registerKeyword("trigger", [this](std::istream& theStream) {
		const commonItems::stringOfItem triggerString(theStream);
		trigger = triggerString.getString();
	});
	registerKeyword("fire_only_once", [this](std::istream& theStream) {
		const commonItems::singleString fireOnlyOnceString(theStream);
		fireOnlyOnce = (fireOnlyOnceString.getString() == "yes");
	});
	registerKeyword("mean_time_to_happen", [this](std::istream& theStream) {
		const commonItems::stringOfItem MTTHString(theStream);
		meanTimeToHappen = MTTHString.getString();
	});
	registerKeyword("immediate", [this](std::istream& theStream) {
		const commonItems::stringOfItem immediateString(theStream);
		immediate = immediateString.getString();
	});
	registerKeyword("option", [this](std::istream& theStream) {
		const EventOption theOption(theStream);
		options.push_back(theOption);
	});
	registerRegex(commonItems::catchallRegex, commonItems::ignoreItem);

	parseStream(theStream);
	clearRegisteredKeywords();
}