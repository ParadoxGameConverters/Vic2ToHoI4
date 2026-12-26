#ifndef HOI4_COUNTRY_COLORS_H
#define HOI4_COUNTRY_COLORS_H



#include "external/common_items/Color.h"
#include <map>
#include <optional>
#include <string>



namespace HoI4
{

struct CountryColor
{
	commonItems::Color color;
	std::optional<std::string> overlord;
};


// Lightens colors too dark to read on the map, and shifts colors too close to another country's. Subjects are kept
// apart from their overlord's color, so dominions that start from it look alike but can still be told apart.
[[nodiscard]] std::map<std::string, commonItems::Color> adjustCountryColors(
	 const std::map<std::string, CountryColor>& countries);

} // namespace HoI4



#endif // HOI4_COUNTRY_COLORS_H
