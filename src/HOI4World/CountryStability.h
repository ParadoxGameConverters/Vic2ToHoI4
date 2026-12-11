#ifndef HOI4_COUNTRY_STABILITY_H
#define HOI4_COUNTRY_STABILITY_H



#include <optional>



namespace HoI4
{

// Stability starts a bit below the HoI4 default, rises with the share of the upper house the ruling party's ideology
// holds (0 to 1), and falls with the average militancy of the population (0 to 10). The result is a percentage.
[[nodiscard]] int convertStability(std::optional<double> rulingPartySupport, double averageMilitancy);

} // namespace HoI4



#endif // HOI4_COUNTRY_STABILITY_H
