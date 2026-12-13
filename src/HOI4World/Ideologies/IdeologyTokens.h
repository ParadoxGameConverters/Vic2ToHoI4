#ifndef SRC_HOI4WORLD_IDEOLOGIES_IDEOLOGYTOKENS_H
#define SRC_HOI4WORLD_IDEOLOGIES_IDEOLOGYTOKENS_H



#include <filesystem>
#include <set>
#include <string>



namespace HoI4
{

// gives the tokens that the game's own files synchronize
[[nodiscard]] std::set<std::string> ImportSynchronizedTokens(const std::filesystem::path& hoi4_path);

// Scripts can only store an ideology in a variable when its name is a synchronized token. This gives the major
// ideologies the game does not synchronize itself, so the converted game can. Ideologies that are not in the converted
// game get no token.
[[nodiscard]] std::set<std::string> GetIdeologyTokens(const std::set<std::string>& major_ideologies,
	 const std::set<std::string>& game_tokens);

} // namespace HoI4



#endif // SRC_HOI4WORLD_IDEOLOGIES_IDEOLOGYTOKENS_H
