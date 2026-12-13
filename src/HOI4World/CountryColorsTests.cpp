#include "external/common_items/external/googletest/googlemock/include/gmock/gmock-matchers.h"
#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/CountryColors.h"
#include <array>
#include <cmath>



namespace
{

float getDistance(const commonItems::Color& one, const commonItems::Color& two)
{
	const auto red = static_cast<float>(one.r() - two.r());
	const auto green = static_cast<float>(one.g() - two.g());
	const auto blue = static_cast<float>(one.b() - two.b());
	return std::sqrt((red * red) + (green * green) + (blue * blue));
}


float getBrightness(const commonItems::Color& color)
{
	return (299.0F * static_cast<float>(color.r()) + 587.0F * static_cast<float>(color.g()) +
				  114.0F * static_cast<float>(color.b())) /
			 1000.0F;
}

} // namespace



TEST(HoI4World_CountryColorsTests, DistinctColorsAreUnchanged)
{
	const commonItems::Color red(std::array{200, 40, 40});
	const commonItems::Color blue(std::array{60, 60, 220});

	const auto colors = HoI4::adjustCountryColors({{"ONE", {.color = red}}, {"TWO", {.color = blue}}});

	EXPECT_THAT(colors, testing::UnorderedElementsAre(testing::Pair("ONE", red), testing::Pair("TWO", blue)));
}


TEST(HoI4World_CountryColorsTests, DarkColorsAreBrightened)
{
	const commonItems::Color dark(std::array{29, 54, 25});

	const auto colors = HoI4::adjustCountryColors({{"ONE", {.color = dark}}});

	ASSERT_TRUE(colors.contains("ONE"));
	EXPECT_LT(getBrightness(dark), 70.0F);
	EXPECT_GE(getBrightness(colors.at("ONE")), 70.0F);
}


TEST(HoI4World_CountryColorsTests, IdenticalColorsAreMovedApart)
{
	const commonItems::Color red(std::array{158, 49, 43});

	const auto colors =
		 HoI4::adjustCountryColors({{"ONE", {.color = red}}, {"TWO", {.color = red}}, {"TRE", {.color = red}}});

	ASSERT_EQ(colors.size(), 3);
	EXPECT_EQ(colors.at("ONE"), red);
	EXPECT_GE(getDistance(colors.at("ONE"), colors.at("TWO")), 12.0F);
	EXPECT_GE(getDistance(colors.at("ONE"), colors.at("TRE")), 12.0F);
	EXPECT_GE(getDistance(colors.at("TWO"), colors.at("TRE")), 12.0F);
}


TEST(HoI4World_CountryColorsTests, SubjectsAreKeptApartFromTheirOverlordAndEachOther)
{
	const commonItems::Color red(std::array{200, 40, 40});
	const commonItems::Color darkerRed(std::array{190, 38, 38});

	const auto colors = HoI4::adjustCountryColors({
		 {"AAA", {.color = darkerRed, .overlord = "OVR"}},
		 {"BBB", {.color = darkerRed, .overlord = "OVR"}},
		 {"OVR", {.color = red}},
	});

	ASSERT_EQ(colors.size(), 3);
	EXPECT_EQ(colors.at("OVR"), red);
	EXPECT_GE(getDistance(colors.at("OVR"), colors.at("AAA")), 30.0F);
	EXPECT_GE(getDistance(colors.at("OVR"), colors.at("BBB")), 30.0F);
	EXPECT_GE(getDistance(colors.at("AAA"), colors.at("BBB")), 12.0F);
}


TEST(HoI4World_CountryColorsTests, SubjectsWithDistinctColorsKeepThem)
{
	const commonItems::Color red(std::array{200, 40, 40});
	const commonItems::Color green(std::array{40, 200, 40});

	const auto colors =
		 HoI4::adjustCountryColors({{"AAA", {.color = green, .overlord = "OVR"}}, {"OVR", {.color = red}}});

	EXPECT_THAT(colors, testing::UnorderedElementsAre(testing::Pair("AAA", green), testing::Pair("OVR", red)));
}
