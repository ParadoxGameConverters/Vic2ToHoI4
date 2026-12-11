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
		// a title is either a lone key, or a block with a key and the trigger it is shown for
		std::string conditionalTitle = "= {\n";
		commonItems::parser titleParser;
		titleParser.registerRegex(commonItems::catchallRegex,
			 [&conditionalTitle](const std::string& itemName, std::istream& theStream) {
				 conditionalTitle += "\t\t" + itemName + " " + commonItems::stringOfItem(theStream).getString() + "\n";
			 });
		titleParser.parseStream(theStream);

		if (titleParser.foundScalar())
		{
			title = *titleParser.getScalar();
			return;
		}
		conditionalTitles.push_back(conditionalTitle + "\t}");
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