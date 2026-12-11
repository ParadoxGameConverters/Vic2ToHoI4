#include "src/OutHoi4/OutTechnologySharingGroups.h"
#include "external/common_items/Log.h"
#include <fstream>
#include <ranges>



void HoI4::outputTechnologySharingGroup(std::ostream& output, const std::string& overlordTag)
{
	output << "technology_sharing_group = {\n";
	output << "\tid = " << overlordTag << "_research\n";
	output << "\tname = " << overlordTag << "_research_name\n";
	output << "\tdesc = " << overlordTag << "_research_desc\n";
	output << "\tpicture = GFX_technology_sharing_default\n";
	output << "\n";
	output << "\tresearch_sharing_per_country_bonus = 0.1\n";
	output << "\n";
	output << "\tavailable = {\n";
	output << "\t\tOR = {\n";
	output << "\t\t\ttag = " << overlordTag << "\n";
	output << "\t\t\tis_subject_of = " << overlordTag << "\n";
	output << "\t\t}\n";
	output << "\t}\n";
	output << "}\n";
}


void HoI4::outputTechnologySharingGroups(const std::map<std::string, std::shared_ptr<Country>>& countries,
	 const std::filesystem::path& outputName)
{
	Log(LogLevel::Info) << "\t\tWriting technology sharing groups";

	const auto filename = "output" / outputName / "common/technology_sharing/converter_tech_sharing_groups.txt";
	std::ofstream output(filename);
	if (!output.is_open())
	{
		throw std::runtime_error("Could not create " + filename.string());
	}

	for (const auto& [tag, country]: countries)
	{
		if (country->getPuppets().empty() || !country->getCapitalState())
		{
			continue;
		}

		outputTechnologySharingGroup(output, tag);
		output << "\n";
	}
	output.close();
}
