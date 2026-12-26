#ifndef SRC_OUTHOI4_DOCTRINES_OUTIDEOLOGICALSUBDOCTRINES_H
#define SRC_OUTHOI4_DOCTRINES_OUTIDEOLOGICALSUBDOCTRINES_H



#include <filesystem>
#include <map>
#include <set>
#include <string>



namespace HoI4
{

// writes the subdoctrines of the major ideologies. Those of the other ideologies are left out of the game.
void OutputIdeologicalSubdoctrines(const std::filesystem::path& output_name,
	 const std::set<std::string>& major_ideologies,
	 const std::map<std::string, std::string>& ideological_subdoctrines);

} // namespace HoI4



#endif // SRC_OUTHOI4_DOCTRINES_OUTIDEOLOGICALSUBDOCTRINES_H