#include "external/common_items/external/googletest/googlemock/include/gmock/gmock-matchers.h"
#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/Sounds/SoundEffect.h"
#include "src/HOI4World/Sounds/SoundEffectsFactory.h"



namespace
{

HoI4::SoundEffectsFactory createFactory()
{
	return HoI4::SoundEffectsFactory(
		 HoI4::CultureVoicesMapper({
			  HoI4::CultureVoicesLink{.voices = {"GER"}, .cultureGroups = {"germanic"}},
			  HoI4::CultureVoicesLink{.voices = {"AUS", "GER"}, .cultures = {"south_german"}},
			  HoI4::CultureVoicesLink{.voices = {"MISSING_DLC", "conv_SIA"}, .cultures = {"thai"}},
			  HoI4::CultureVoicesLink{.voices = {"MISSING_DLC"}, .cultures = {"lao"}},
		 }),
		 HoI4::Voices{
			  {"GER",
					{
						 {"infantry_idle", {"de_idle_001", "de_idle_002"}},
						 {"infantry_retreat", {"de_retreat_001"}},
					}},
			  {"AUS",
					{
						 {"infantry_idle", {"aus_idle_001", "de_idle_001"}},
						 {"infantry_move_out", {"aus_move_out_001"}},
					}},
			  {"conv_SIA", {{"infantry_idle", {"conv_sia_idle_001"}}}},
		 });
}

} // namespace



TEST(HoI4World_Sounds_SoundEffectsFactory, CountriesGetTheVoicesOfTheirCulture)
{
	const auto soundEffects = createFactory().createSoundEffects("TAG", "north_german", "germanic");

	EXPECT_THAT(soundEffects,
		 testing::ElementsAre(HoI4::SoundEffect("TAG_infantry_idle", {"de_idle_001", "de_idle_002"}),
			  HoI4::SoundEffect("TAG_infantry_retreat", {"de_retreat_001"})));
}


TEST(HoI4World_Sounds_SoundEffectsFactory, SeveralVoicesAreMixedWithoutDuplicates)
{
	const auto soundEffects = createFactory().createSoundEffects("TAG", "south_german", "germanic");

	EXPECT_THAT(soundEffects,
		 testing::ElementsAre(HoI4::SoundEffect("TAG_infantry_idle", {"aus_idle_001", "de_idle_001", "de_idle_002"}),
			  HoI4::SoundEffect("TAG_infantry_retreat", {"de_retreat_001"}),
			  HoI4::SoundEffect("TAG_infantry_move_out", {"aus_move_out_001"})));
}


TEST(HoI4World_Sounds_SoundEffectsFactory, MissingVoicesAreSkipped)
{
	const auto factory = createFactory();

	EXPECT_THAT(factory.createSoundEffects("TAG", "thai", ""),
		 testing::ElementsAre(HoI4::SoundEffect("TAG_infantry_idle", {"conv_sia_idle_001"})));
	EXPECT_TRUE(factory.createSoundEffects("TAG", "lao", "").empty());
}


TEST(HoI4World_Sounds_SoundEffectsFactory, UnmappedCulturesGetNoSoundEffects)
{
	EXPECT_TRUE(createFactory().createSoundEffects("TAG", "unmapped_culture", "unmapped_group").empty());
}


TEST(HoI4World_Sounds_SoundEffectsFactory, CountriesHoI4AlreadyVoicesGetNoSoundEffects)
{
	EXPECT_TRUE(createFactory().createSoundEffects("GER", "north_german", "germanic").empty());
	EXPECT_TRUE(createFactory().createSoundEffects("AUS", "south_german", "germanic").empty());
}
