#ifndef OUT_HOI4_TECHNOLOGY_SHARING_GROUPS_H
#define OUT_HOI4_TECHNOLOGY_SHARING_GROUPS_H



#include "src/HOI4World/HoI4Country.h"
#include <filesystem>
#include <map>
#include <memory>
#include <ostream>
#include <string>



namespace HoI4
{

// The group in which an overlord and its subjects share technologies. The histories of the overlord and of its
// subjects add them to the group.
void outputTechnologySharingGroup(std::ostream& output, const std::string& overlordTag);

void outputTechnologySharingGroups(const std::map<std::string, std::shared_ptr<Country>>& countries,
	 const std::filesystem::path& outputName);

} // namespace HoI4



#endif // OUT_HOI4_TECHNOLOGY_SHARING_GROUPS_H
