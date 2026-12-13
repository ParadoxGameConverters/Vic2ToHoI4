#include "src/OutHoi4/Ideologies/OutIdeologyTokens.h"
#include "src/HOI4World/Ideologies/IdeologyTokens.h"
#include <fstream>
#include <stdexcept>



void HoI4::OutputIdeologyTokens(const std::filesystem::path& output_name,
	 const std::set<std::string>& major_ideologies,
	 const std::filesystem::path& hoi4_path)
{
	const std::filesystem::path folder = "output" / output_name / "common/synchronized_dynamic_tokens";
	std::filesystem::create_directories(folder);

	const std::filesystem::path path = folder / "converter_tokens.txt";
	std::ofstream out(path);
	if (!out.is_open())
	{
		throw std::runtime_error("Could not create " + path.string());
	}

	for (const auto& token: GetIdeologyTokens(major_ideologies, ImportSynchronizedTokens(hoi4_path)))
	{
		out << token << "\n";
	}
}
