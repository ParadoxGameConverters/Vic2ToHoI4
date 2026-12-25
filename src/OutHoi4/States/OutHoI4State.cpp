#include "src/OutHoi4/States/OutHoI4State.h"
#include <iomanip>



namespace
{

void outputMajorCultureFlags(std::ostream& output, const std::set<std::string>& majorCultures)
{
	for (const auto& majorCulture: majorCultures)
	{
		output << "\t\tset_state_flag = major_culture_" << majorCulture << "_flag\n";
	}
}

} // namespace



void HoI4::outputHoI4State(std::ostream& output, const State& theState, const bool debugEnabled)
{
	output << "\n";
	output << "state={"
			 << "\n";
	output << "\tid=" << theState.getID() << "\n";
	output << "\tname=\"STATE_" << theState.getID() << "\"\n";
	if (theState.hasResources())
	{
		output << "\tresources={\n";
		output << std::fixed;
		output << std::setprecision(3);
		for (const auto& resource: theState.getResources())
		{
			output << "\t\t" << resource.first << "=" << resource.second << "\n";
		}
		output << "\t}\n";
	}
	if (theState.isImpassable())
	{
		output << "\timpassable = yes\n";
	}
	output << "\n";
	output << "\thistory={\n";
	if (!theState.getOwner().empty())
	{
		output << "\t\towner = " << theState.getOwner() << "\n";
	}
	if (!theState.isImpassable())
	{
		if (theState.getVPLocation())
		{
			if (debugEnabled)
			{
				output << "\t\tvictory_points = {\n";
				output << "\t\t\t" << *theState.getVPLocation() << " 10\n";
				output << "\t\t}\n";
				for (auto VP: theState.getDebugVPs())
				{
					if (VP == theState.getVPLocation())
					{
						continue;
					}
					output << "\t\tvictory_points = { " << VP << " 5\n";
					output << "\t}\n";
				}
				for (auto VP: theState.getSecondaryDebugVPs())
				{
					if (VP == theState.getVPLocation())
					{
						continue;
					}
					output << "\t\tvictory_points = { " << VP << " 1 }\n";
				}
			}
			else
			{
				output << "\t\tvictory_points = {\n";
				output << "\t\t\t" << *theState.getVPLocation() << " " << theState.getVpValue() << " \n";
				output << "\t\t}\n";
			}
		}
	}
	if (!theState.isImpassable())
	{
		output << "\t\tbuildings = {\n";
		output << "\t\t\tinfrastructure = " << static_cast<int>(theState.getInfrastructure()) << "\n";
		output << "\t\t\tindustrial_complex = " << theState.getCivFactories() << "\n";
		output << "\t\t\tarms_factory = " << theState.getMilFactories() << "\n";
		if (theState.getDockyards() > 0)
		{
			output << "\t\t\tdockyard = " << theState.getDockyards() << "\n";
		}

		output << "\t\t\tair_base = " << theState.getAirbaseLevel() << "\n";

		for (const auto& [location, buildings]: theState.getProvinceBuildings())
		{
			output << "\t\t\t" << location << " = {\n";
			for (const auto& [building, level, allowedStr]: buildings)
			{
				if (allowedStr)
				{
					output << "\t\t\t\t" << building << " = {\n";
					output << "\t\t\t\t\tlevel = " << level << "\n";
					output << "\t\t\t\t\tallowed = {\n";
					output << "\t\t\t\t\t\t" << *allowedStr << "\n";
					output << "\t\t\t\t\t}\n";
					output << "\t\t\t\t}\n";
				}
				else
				{
					output << "\t\t\t\t" << building << " = " << level << "\n";
				}
			}
			output << "\t\t\t}\n";
		}
		output << "\n";
		output << "\t\t}\n";
	}
	for (const auto& core: theState.getCores())
	{
		output << "\t\tadd_core_of = " << core << "\n";
	}
	for (const auto& claim: theState.getClaims())
	{
		output << "\t\tadd_claim_by = " << claim << "\n";
	}
	outputMajorCultureFlags(output, theState.getMajorCultures());
	for (const auto& countryControlledProvinces: theState.getControlledProvinces())
	{
		output << "\t\t" << countryControlledProvinces.first << " = {\n";
		for (auto province: countryControlledProvinces.second)
		{
			output << "\t\t\tset_province_controller = " << province << "\n";
		}
		output << "\t\t}\n";
	}
	output << "\t}\n";
	output << "\n";
	output << "\tprovinces={\n";
	output << "\t\t";
	for (const auto& provinceNumber: theState.getProvinces())
	{
		output << provinceNumber << " ";
	}
	output << "\n";
	output << "\t}\n";
	output << "\tmanpower=" << theState.getManpower() << "\n";
	output << "\tbuildings_max_level_factor=1.000\n";
	output << "\tstate_category=" << theState.getCategory() << "\n";
	output << "\n";
	output << "\tlocal_supplies=10.0\n";
	output << "}\n";
}