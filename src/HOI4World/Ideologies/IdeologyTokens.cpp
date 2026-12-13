#include "src/HOI4World/Ideologies/IdeologyTokens.h"
#include "external/common_items/OSCompatibilityLayer.h"
#include <algorithm>
#include <fstream>
#include <iterator>
#include <sstream>



std::set<std::string> HoI4::ImportSynchronizedTokens(const std::filesystem::path& hoi4_path)
{
	std::set<std::string> tokens;

	const std::filesystem::path folder = hoi4_path / "common/synchronized_dynamic_tokens";
	for (const auto& filename: commonItems::GetAllFilesInFolder(folder))
	{
		std::ifstream file(folder / filename);
		std::string line;
		while (std::getline(file, line))
		{
			// a file has one token on each line, and can have comments
			std::istringstream line_stream(line.substr(0, line.find('#')));
			std::string token;
			if (line_stream >> token)
			{
				tokens.insert(token);
			}
		}
	}

	return tokens;
}


std::set<std::string> HoI4::GetIdeologyTokens(const std::set<std::string>& major_ideologies,
	 const std::set<std::string>& game_tokens)
{
	std::set<std::string> ideology_tokens;
	std::ranges::set_difference(major_ideologies, game_tokens, std::inserter(ideology_tokens, ideology_tokens.end()));

	return ideology_tokens;
}
