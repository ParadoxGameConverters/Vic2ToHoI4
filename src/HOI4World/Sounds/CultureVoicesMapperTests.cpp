#include "external/common_items/external/googletest/googlemock/include/gmock/gmock-matchers.h"
#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/Sounds/CultureVoicesMapper.h"
#include "src/HOI4World/Sounds/CultureVoicesMapperFactory.h"



TEST(HoI4World_Sounds_CultureVoicesMapper, UnmatchedCulturesHaveNoVoices)
{
	const auto mapper = HoI4::CultureVoicesMapper::Factory().getMapper();

	EXPECT_TRUE(mapper->getVoices("unmatched_culture", "unmatched_group").empty());
	EXPECT_TRUE(HoI4::CultureVoicesMapper().getVoices("south_german", "germanic").empty());
}


TEST(HoI4World_Sounds_CultureVoicesMapper, CulturesAreMatched)
{
	const auto mapper = HoI4::CultureVoicesMapper::Factory().getMapper();

	EXPECT_THAT(mapper->getVoices("thai", "unmatched_group"), testing::ElementsAre("SIA", "conv_SIA"));
}


TEST(HoI4World_Sounds_CultureVoicesMapper, CultureGroupsAreMatchedWhenCulturesAreNot)
{
	const auto mapper = HoI4::CultureVoicesMapper::Factory().getMapper();

	EXPECT_THAT(mapper->getVoices("north_german", "germanic"), testing::ElementsAre("GER"));
	EXPECT_THAT(mapper->getVoices("lao", "lao_group"), testing::ElementsAre("SIA", "conv_SIA"));
}


TEST(HoI4World_Sounds_CultureVoicesMapper, CultureMatchesWinOverCultureGroupMatches)
{
	const auto mapper = HoI4::CultureVoicesMapper::Factory().getMapper();

	EXPECT_THAT(mapper->getVoices("south_german", "germanic"), testing::ElementsAre("AUS", "GER"));
}


TEST(HoI4World_Sounds_CultureVoicesMapper, VoicesOfSeveralLinksAreCombinedWithoutDuplicates)
{
	const HoI4::CultureVoicesMapper mapper({
		 HoI4::CultureVoicesLink{.voices = {"AUS", "GER"}, .cultures = {"south_german"}},
		 HoI4::CultureVoicesLink{.voices = {"GER", "HOL"}, .cultures = {"south_german"}},
	});

	EXPECT_THAT(mapper.getVoices("south_german", ""), testing::ElementsAre("AUS", "GER", "HOL"));
}


TEST(HoI4World_Sounds_CultureVoicesMapper, VoicesOfSeveralCultureGroupLinksAreCombinedWithoutDuplicates)
{
	const HoI4::CultureVoicesMapper mapper({
		 HoI4::CultureVoicesLink{.voices = {"AUS", "GER"}, .cultureGroups = {"germanic"}},
		 HoI4::CultureVoicesLink{.voices = {"GER", "HOL"}, .cultureGroups = {"germanic"}},
	});

	EXPECT_THAT(mapper.getVoices("unmatched_culture", "germanic"), testing::ElementsAre("AUS", "GER", "HOL"));
}


TEST(HoI4World_Sounds_CultureVoicesMapper, CulturesOfLinksWithoutVoicesFallBackToTheirCultureGroup)
{
	const HoI4::CultureVoicesMapper mapper({
		 HoI4::CultureVoicesLink{.voices = {}, .cultures = {"south_german"}},
		 HoI4::CultureVoicesLink{.voices = {"GER"}, .cultureGroups = {"germanic"}},
	});

	EXPECT_THAT(mapper.getVoices("south_german", "germanic"), testing::ElementsAre("GER"));
}