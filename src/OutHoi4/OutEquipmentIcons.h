#ifndef OUT_HOI4_EQUIPMENT_ICONS_H
#define OUT_HOI4_EQUIPMENT_ICONS_H



#include <filesystem>
#include <set>
#include <string>



namespace HoI4
{

// HoI4's files that assign equipment icons to countries fail to load where they name a country that is not in the
// game. This writes copies of those files without the countries that are not among the given tags. Files that the
// blank mod already replaces are left alone.
void outputEquipmentIcons(const std::filesystem::path& hoi4Path,
	 const std::set<std::string>& tags,
	 const std::filesystem::path& outputName);

} // namespace HoI4



#endif // OUT_HOI4_EQUIPMENT_ICONS_H
