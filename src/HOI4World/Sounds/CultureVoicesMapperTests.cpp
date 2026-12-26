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
	const auto mapper = HoI4::CultureVoicesMapper::Factory().getMapper();

	EXPECT_THAT(mapper->getVoices("flemish", "unmatched_group"), testing::ElementsAre("HOL", "BEL", "FRA"));
	EXPECT_THAT(mapper->getVoices("unmatched_culture", "beneluxian"), testing::ElementsAre("HOL", "BEL", "FRA"));
}


TEST(HoI4World_Sounds_CultureVoicesMapper, LinksWithoutVoicesAreSkipped)
{
	const auto mapper = HoI4::CultureVoicesMapper::Factory().getMapper();

	EXPECT_THAT(mapper->getVoices("swiss", "germanic"), testing::ElementsAre("GER"));
	EXPECT_TRUE(mapper->getVoices("swiss", "unmatched_group").empty());
}


TEST(HoI4World_Sounds_CultureVoicesMapper, MappersCanBeMadeFromVoices)
{
	const HoI4::CultureVoicesMapper mapper({{"south_german", {"AUS", "GER"}}}, {{"germanic", {"GER"}}});

	EXPECT_THAT(mapper.getVoices("south_german", "germanic"), testing::ElementsAre("AUS", "GER"));
	EXPECT_THAT(mapper.getVoices("north_german", "germanic"), testing::ElementsAre("GER"));
	EXPECT_TRUE(mapper.getVoices("north_german", "unmatched_group").empty());
}
