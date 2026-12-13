#include "src/OutHoi4/OutEquipmentIcons.h"
#include "external/common_items/Log.h"
#include "external/common_items/OSCompatibilityLayer.h"
#include "src/HOI4World/TagBlocks.h"
#include <fstream>
#include <sstream>
#include <vector>



namespace
{

const std::filesystem::path iconsFolder = "gfx/interface/equipmentdesigner/graphic_db";


std::vector<std::filesystem::path> getIconsFolders(const std::filesystem::path& hoi4Path)
{
	std::vector<std::filesystem::path> iconsFolders{hoi4Path / iconsFolder};
	for (const std::string dlcFolder: {"integrated_dlc", "dlc"})
	{
		for (const auto& dlc: commonItems::GetAllSubfolders(hoi4Path / dlcFolder))
		{
			iconsFolders.push_back(hoi4Path / dlcFolder / dlc / iconsFolder);
		}
	}

	return iconsFolders;
}

} // namespace



void HoI4::outputEquipmentIcons(const std::filesystem::path& hoi4Path,
	 const std::set<std::string>& tags,
	 const std::filesystem::path& outputName)
{
	Log(LogLevel::Info) << "\t\tWriting equipment icons";

	const auto outputFolder = "output" / outputName / iconsFolder;
	for (const auto& folder: getIconsFolders(hoi4Path))
	{
		for (const auto& filename: commonItems::GetAllFilesInFolder(folder))
		{
			if (filename.extension() != ".txt" || commonItems::DoesFileExist(outputFolder / filename))
			{
				continue;
			}

			std::ifstream input(folder / filename, std::ios::binary);
			if (!input.is_open())
			{
				continue;
			}
			std::stringstream icons;
			icons << input.rdbuf();
			input.close();

			const auto cleanedIcons = removeBlocksOfMissingTags(icons.str(), tags);
			if (cleanedIcons == icons.str())
			{
				continue;
			}

			std::filesystem::create_directories(outputFolder);
			std::ofstream output(outputFolder / filename, std::ios::binary);
			if (!output.is_open())
			{
				throw std::runtime_error("Could not create " + (outputFolder / filename).string());
			}
			output << cleanedIcons;
			output.close();
		}
	}
}
