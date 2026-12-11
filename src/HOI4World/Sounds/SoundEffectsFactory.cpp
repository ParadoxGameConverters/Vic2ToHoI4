#include "src/HOI4World/Sounds/SoundEffectsFactory.h"
#include "external/common_items/Log.h"
#include "src/HOI4World/Sounds/CultureVoicesMapperFactory.h"
#include <algorithm>
#include <array>
#include <iterator>



namespace
{

constexpr std::array soundEffectTypes{
	 "infantry_idle",
	 "infantry_neutral_combat",
	 "infantry_positive_combat",
	 "infantry_retreat",
	 "infantry_move_out",
};

} // namespace



HoI4::SoundEffectsFactory::SoundEffectsFactory(const std::filesystem::path& hoi4Directory):
	 cultureVoicesMapper(*CultureVoicesMapper::Factory().getMapper()),
	 voices(importVoices(getSoundFolders(hoi4Directory)))
{
}


std::vector<HoI4::SoundEffect> HoI4::SoundEffectsFactory::createSoundEffects(
	 const std::map<std::string, std::shared_ptr<Country>>& countries) const
{
	std::vector<SoundEffect> soundEffects;

	int voicedCountries = 0;
	for (const auto& [tag, country]: countries)
	{
		const auto countrySoundEffects =
			 createSoundEffects(tag, country->getPrimaryCulture(), country->getPrimaryCultureGroup());
		if (!countrySoundEffects.empty())
		{
			++voicedCountries;
		}
		std::ranges::copy(countrySoundEffects, std::back_inserter(soundEffects));
	}

	Log(LogLevel::Info) << "\tGave voices to " << voicedCountries << " countries.";
	return soundEffects;
}


std::vector<HoI4::SoundEffect> HoI4::SoundEffectsFactory::createSoundEffects(const std::string& tag,
	 const std::string& culture,
	 const std::string& cultureGroup) const
{
	// HoI4 already voices this tag, and a second definition would be rejected.
	if (voices.contains(tag))
	{
		return {};
	}

	std::vector<SoundEffect> soundEffects;

	const auto countryVoices = cultureVoicesMapper.getVoices(culture, cultureGroup);
	for (const std::string type: soundEffectTypes)
	{
		std::vector<std::string> sounds;
		for (const auto& voice: countryVoices)
		{
			const auto voiceItr = voices.find(voice);
			if (voiceItr == voices.end())
			{
				continue;
			}
			const auto typeItr = voiceItr->second.find(type);
			if (typeItr == voiceItr->second.end())
			{
				continue;
			}
			std::ranges::copy_if(typeItr->second, std::back_inserter(sounds), [&sounds](const std::string& sound) {
				return std::ranges::find(sounds, sound) == sounds.end();
			});
		}

		if (!sounds.empty())
		{
			soundEffects.emplace_back(tag + '_' + type, sounds);
		}
	}

	return soundEffects;
}
