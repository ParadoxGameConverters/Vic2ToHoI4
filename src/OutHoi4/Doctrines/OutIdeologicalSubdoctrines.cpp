#include "src/OutHoi4/Doctrines/OutIdeologicalSubdoctrines.h"
#include <fstream>
#include <sstream>
#include <stdexcept>



void HoI4::OutputIdeologicalSubdoctrines(const std::filesystem::path& output_name,
	 const std::set<std::string>& major_ideologies,
	 const std::map<std::string, std::string>& ideological_subdoctrines)
{
	const std::filesystem::path folder = "output" / output_name / "common/doctrines/subdoctrines/land";
	std::filesystem::create_directories(folder);

	const std::filesystem::path path = folder / "ideological_subdoctrines.txt";
	std::ofstream out(path);
	if (!out.is_open())
	{
		throw std::runtime_error("Could not create " + path.string());
	}

	for (const auto& ideology: major_ideologies)
	{
		const auto subdoctrines = ideological_subdoctrines.find(ideology);
		if (subdoctrines == ideological_subdoctrines.end())
		{
			continue;
		}

		// the subdoctrines are indented in the configurable, but are at the top level in the game
		std::istringstream lines(subdoctrines->second);
		std::string line;
		while (std::getline(lines, line))
		{
			out << (line.starts_with('\t') ? line.substr(1) : line) << "\n";
		}
		out << "\n";
	}
}