#include "external/common_items/external/googletest/googlemock/include/gmock/gmock-matchers.h"
#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/States/MajorCultures.h"
#include "src/V2World/Pops/Pop.h"
#include "src/V2World/Provinces/ProvinceBuilder.h"



using Vic2::Pop;
using Vic2::PopOptions;



TEST(HoI4World_States_MajorCulturesTests, NoProvincesGiveNoMajorCultures)
{
	EXPECT_TRUE(HoI4::DetermineMajorCulturesInState({}, {}).empty());
}


TEST(HoI4World_States_MajorCulturesTests, ProvincesWithoutPopsGiveNoMajorCultures)
{
	const std::map<int, std::shared_ptr<Vic2::Province>> source_provinces{
		 {1, Vic2::Province::Builder().setNumber(1).build()}};

	EXPECT_TRUE(HoI4::DetermineMajorCulturesInState({1}, source_provinces).empty());
}


TEST(HoI4World_States_MajorCulturesTests, CulturesWithAtLeastAQuarterOfThePeopleAreMajor)
{
	const std::map<int, std::shared_ptr<Vic2::Province>> source_provinces{{1,
		 Vic2::Province::Builder()
			  .setNumber(1)
			  .setPops({Pop(PopOptions{.type = "farmers", .culture = "big_culture", .size = 500}),
					Pop(PopOptions{.type = "farmers", .culture = "quarter_culture", .size = 250}),
					Pop(PopOptions{.type = "farmers", .culture = "small_culture", .size = 249}),
					Pop(PopOptions{.type = "farmers", .culture = "tiny_culture", .size = 1})})
			  .build()}};

	EXPECT_THAT(HoI4::DetermineMajorCulturesInState({1}, source_provinces),
		 testing::UnorderedElementsAre("big_culture", "quarter_culture"));
}


TEST(HoI4World_States_MajorCulturesTests, PeopleAreCountedAcrossAllSourceProvinces)
{
	const std::map<int, std::shared_ptr<Vic2::Province>> source_provinces{
		 {1,
			  Vic2::Province::Builder()
					.setNumber(1)
					.setPops({Pop(PopOptions{.type = "farmers", .culture = "first_culture", .size = 500})})
					.build()},
		 {2,
			  Vic2::Province::Builder()
					.setNumber(2)
					.setPops({Pop(PopOptions{.type = "farmers", .culture = "second_culture", .size = 500})})
					.build()}};

	EXPECT_THAT(HoI4::DetermineMajorCulturesInState({1, 2}, source_provinces),
		 testing::UnorderedElementsAre("first_culture", "second_culture"));
}


TEST(HoI4World_States_MajorCulturesTests, MissingSourceProvincesAreSkipped)
{
	const std::map<int, std::shared_ptr<Vic2::Province>> source_provinces{{1,
		 Vic2::Province::Builder()
			  .setNumber(1)
			  .setPops({Pop(PopOptions{.type = "farmers", .culture = "culture", .size = 100})})
			  .build()}};

	EXPECT_THAT(HoI4::DetermineMajorCulturesInState({1, 2}, source_provinces), testing::UnorderedElementsAre("culture"));
}
