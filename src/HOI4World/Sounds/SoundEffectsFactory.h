#ifndef SOUND_EFFECTS_FACTORY_H
#define SOUND_EFFECTS_FACTORY_H



#include "src/HOI4World/HoI4Country.h"
#include "src/HOI4World/Sounds/CultureVoicesMapper.h"
#include "src/HOI4World/Sounds/SoundEffect.h"
#include "src/HOI4World/Sounds/VoicesImporter.h"
#include <filesystem>
#include <map>
#include <memory>
#include <vector>



namespace HoI4
{

class SoundEffectsFactory
{
  public:
	explicit SoundEffectsFactory(const std::filesystem::path& hoi4Directory);
	SoundEffectsFactory(CultureVoicesMapper cultureVoicesMapper, Voices voices):
		 cultureVoicesMapper(std::move(cultureVoicesMapper)), voices(std::move(voices))
	{
	}

	[[nodiscard]] std::vector<SoundEffect> createSoundEffects(
		 const std::map<std::string, std::shared_ptr<Country>>& countries) const;

	// The sound effects that give a country the voices of its culture. None for a country HoI4 already voices.
	[[nodiscard]] std::vector<SoundEffect> createSoundEffects(const std::string& tag,
		 const std::string& culture,
		 const std::string& cultureGroup) const;

  private:
	CultureVoicesMapper cultureVoicesMapper;
	Voices voices;
};

} // namespace HoI4



#endif // SOUND_EFFECTS_FACTORY_H
