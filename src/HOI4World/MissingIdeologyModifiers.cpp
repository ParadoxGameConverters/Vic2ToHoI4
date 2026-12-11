#include "src/HOI4World/MissingIdeologyModifiers.h"
#include <regex>



std::string HoI4::removeIdeologyModifiers(const std::string& script, const std::set<std::string>& ideologies)
{
	auto cleanedScript = script;
	for (const auto& ideology: ideologies)
	{
		const std::regex modifierLine("[ \\t]*\\b" + ideology + "_(drift|acceptance)[ \\t]*=[^\\n]*\\n?");
		cleanedScript = std::regex_replace(cleanedScript, modifierLine, "");
	}

	return cleanedScript;
}
