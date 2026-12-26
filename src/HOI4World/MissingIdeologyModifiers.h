#ifndef HOI4_MISSING_IDEOLOGY_MODIFIERS_H
#define HOI4_MISSING_IDEOLOGY_MODIFIERS_H



#include <set>
#include <string>



namespace HoI4
{

// HoI4 only knows the drift and acceptance modifiers of ideologies that exist in the game. This removes the lines that
// set those modifiers for the given ideologies from a script.
[[nodiscard]] std::string removeIdeologyModifiers(const std::string& script, const std::set<std::string>& ideologies);

} // namespace HoI4



#endif // HOI4_MISSING_IDEOLOGY_MODIFIERS_H
