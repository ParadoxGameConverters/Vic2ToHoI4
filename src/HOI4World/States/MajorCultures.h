#ifndef SRC_HOI4_WORLD_STATES_MAJOR_CULTURES_H
#define SRC_HOI4_WORLD_STATES_MAJOR_CULTURES_H



#include "src/V2World/Provinces/Province.h"
#include <map>
#include <memory>
#include <set>
#include <string>



namespace HoI4
{

// A culture is major in a state when at least a quarter of the people in the state's source provinces belong to it
[[nodiscard]] std::set<std::string> DetermineMajorCulturesInState(const std::set<int>& source_province_numbers,
	 const std::map<int, std::shared_ptr<Vic2::Province>>& source_provinces);

} // namespace HoI4



#endif // SRC_HOI4_WORLD_STATES_MAJOR_CULTURES_H
