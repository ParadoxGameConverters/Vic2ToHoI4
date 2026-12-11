#include "src/HOI4World/Sounds/VoicesImporter.h"
#include "external/common_items/Log.h"
#include "external/common_items/OSCompatibilityLayer.h"
#include "external/common_items/Parser.h"
#include "external/common_items/ParserHelpers.h"
#include <regex>
#include <utility>



namespace
{

// Infantry voice sound effects, such as GER_infantry_idle: the voice, then the sound effect type.
const std::regex& getVoiceSoundEffectRegex()
{
	static const std::regex voiceSoundEffectRegex(
		 "(.+)_(infantry_(idle|neutral_combat|positive_combat|retreat|move_out))");
	return voiceSoundEffectRegex;
}

} // namespace



std::vector<std::filesystem::path> HoI4::getSoundFolders(const std::filesystem::path& hoi4Directory)
{
	std::vector<std::filesystem::path> soundFolders{hoi4Directory / "sound"};
	for (const std::string dlcFolder: {"integrated_dlc", "dlc"})
	{
		for (const auto& dlc: commonItems::GetAllSubfolders(hoi4Directory / dlcFolder))
		{
			soundFolders.push_back(hoi4Directory / dlcFolder / dlc / "sound");
		}
	}
	soundFolders.emplace_back("blankmod/sound");

	return soundFolders;
}


HoI4::Voices HoI4::importVoices(const std::vector<std::filesystem::path>& soundFolders)
{
	Voices voices;

	std::string name;
	std::vector<std::string> sounds;

	commonItems::parser soundsParser;
	soundsParser.registerKeyword("sound", [&sounds](std::istream& theStream) {
		sounds.push_back(commonItems::getString(theStream));
	});
	soundsParser.IgnoreUnregisteredItems();

	commonItems::parser soundEffectParser;
	soundEffectParser.registerKeyword("name", [&name](std::istream& theStream) {
		name = commonItems::getString(theStream);
	});
	soundEffectParser.registerKeyword("sounds", [&soundsParser](std::istream& theStream) {
		soundsParser.parseStream(theStream);
	});
	soundEffectParser.IgnoreUnregisteredItems();

	commonItems::parser fileParser;
	fileParser.registerKeyword("soundeffect", [&](std::istream& theStream) {
		soundEffectParser.parseStream(theStream);
		const std::string soundEffectName = std::exchange(name, {});
		std::vector<std::string> soundEffectSounds = std::exchange(sounds, {});

		if (std::smatch match;
			 std::regex_match(soundEffectName, match, getVoiceSoundEffectRegex()) && !soundEffectSounds.empty())
		{
			voices[match[1].str()][match[2].str()] = std::move(soundEffectSounds);
		}
	});
	fileParser.IgnoreUnregisteredItems();

	for (const auto& soundFolder: soundFolders)
	{
		for (const auto& file: commonItems::GetAllFilesInFolder(soundFolder))
		{
			if (file.extension() == ".asset")
			{
				fileParser.parseFile(soundFolder / file);
			}
		}
	}

	Log(LogLevel::Info) << "\tImported " << voices.size() << " voices.";
	return voices;
}
