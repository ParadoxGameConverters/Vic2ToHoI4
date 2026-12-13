#include "src/HOI4World/Doctrines/IdeologicalSubdoctrines.h"
#include "external/common_items/CommonRegexes.h"
#include "external/common_items/Parser.h"
#include "external/common_items/ParserHelpers.h"



std::map<std::string, std::string> HoI4::ImportIdeologicalSubdoctrines()
{
	std::map<std::string, std::string> ideologies_to_subdoctrines;

	commonItems::parser subdoctrines_parser;

	subdoctrines_parser.registerRegex(commonItems::catchallRegex,
		 [&ideologies_to_subdoctrines](const std::string& ideology, std::istream& the_stream) {
			 // need to trim the outer wrapper off things
			 const auto raw_string = commonItems::stringOfItem(the_stream).getString();
			 ideologies_to_subdoctrines.emplace(ideology, raw_string.substr(4, raw_string.size() - 6));
		 });

	subdoctrines_parser.parseFile("Configurables/ideological_subdoctrines.txt");

	return ideologies_to_subdoctrines;
}