#ifndef HOI4_TAG_BLOCKS_H
#define HOI4_TAG_BLOCKS_H



#include <set>
#include <string>



namespace HoI4
{

// Some HoI4 files hold one top-level block per country and fail to load where a block names a country that is not in
// the game. This removes the top-level blocks whose key looks like a tag (such as GER or D01) but is not among the
// given tags. Other top-level blocks, such as default, are kept.
[[nodiscard]] std::string removeBlocksOfMissingTags(const std::string& script, const std::set<std::string>& tags);

} // namespace HoI4



#endif // HOI4_TAG_BLOCKS_H
