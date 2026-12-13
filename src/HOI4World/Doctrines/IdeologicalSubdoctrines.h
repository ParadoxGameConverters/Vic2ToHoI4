#ifndef SRC_HOI4WORLD_DOCTRINES_IDEOLOGICALSUBDOCTRINES_H
#define SRC_HOI4WORLD_DOCTRINES_IDEOLOGICALSUBDOCTRINES_H



#include <map>
#include <string>



namespace HoI4
{

// the subdoctrines that only the countries of one ideology can take, by ideology
std::map<std::string, std::string> ImportIdeologicalSubdoctrines();

} // namespace HoI4



#endif // SRC_HOI4WORLD_DOCTRINES_IDEOLOGICALSUBDOCTRINES_H