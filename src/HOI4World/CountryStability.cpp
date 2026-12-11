#include "src/HOI4World/CountryStability.h"
#include <algorithm>
#include <cmath>



namespace
{

constexpr double baseStability = 30.0;
constexpr double rulingPartySupportWeight = 40.0;
constexpr double contentmentWeight = 15.0;
constexpr double unknownRulingPartySupport = 0.5;
constexpr double neutralMilitancy = 5.0;

} // namespace



int HoI4::convertStability(std::optional<double> rulingPartySupport, double averageMilitancy)
{
	const double support = std::clamp(rulingPartySupport.value_or(unknownRulingPartySupport), 0.0, 1.0);
	// 1 with no militancy, 0 at the militancy where pops start joining rebels, -1 at the maximum
	const double contentment = std::clamp(1.0 - (averageMilitancy / neutralMilitancy), -1.0, 1.0);

	const double stability = baseStability + (rulingPartySupportWeight * support) + (contentmentWeight * contentment);
	return static_cast<int>(std::round(std::clamp(stability, 0.0, 100.0)));
}
