#include "src/HOI4World/LastElection.h"



namespace
{

const date startDate("1936.1.1");
constexpr int yearsPerTerm = 4; // matches the election_frequency of 48 months in the country history

} // namespace



date HoI4::convertLastElection(const date& vic2LastElection)
{
	const auto month = vic2LastElection.getMonth();
	const auto day = vic2LastElection.getDay();

	// the last year whose election day is not after the start
	int year = startDate.getYear();
	if (date(year, month, day) > startDate)
	{
		--year;
	}

	// step back to the nearest year that is in the Vic2 cycle
	const int yearsOffCycle = (((year - vic2LastElection.getYear()) % yearsPerTerm) + yearsPerTerm) % yearsPerTerm;

	return date(year - yearsOffCycle, month, day);
}
