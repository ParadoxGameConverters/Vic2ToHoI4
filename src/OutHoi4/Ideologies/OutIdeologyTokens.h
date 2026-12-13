#ifndef SRC_OUTHOI4_IDEOLOGIES_OUTIDEOLOGYTOKENS_H
#define SRC_OUTHOI4_IDEOLOGIES_OUTIDEOLOGYTOKENS_H



#include <filesystem>
#include <set>
#include <string>



namespace HoI4
{

// writes the tokens of the major ideologies that the game at hoi4_path does not synchronize itself, so the converted
// game synchronizes them too
void OutputIdeologyTokens(const std::filesystem::path& output_name,
	 const std::set<std::string>& major_ideologies,
	 const std::filesystem::path& hoi4_path);

} // namespace HoI4



#endif // SRC_OUTHOI4_IDEOLOGIES_OUTIDEOLOGYTOKENS_H
