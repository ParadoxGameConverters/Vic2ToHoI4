#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/CountryStability.h"



TEST(HoI4World_CountryStabilityTests, UnknownSupportAndCalmPopsGiveMiddlingStability)
{
	EXPECT_EQ(HoI4::convertStability(std::nullopt, 0.0), 65);
}


TEST(HoI4World_CountryStabilityTests, StabilityRisesWithRulingPartySupport)
{
	EXPECT_EQ(HoI4::convertStability(0.0, 0.0), 45);
	EXPECT_EQ(HoI4::convertStability(0.25, 0.0), 55);
	EXPECT_EQ(HoI4::convertStability(1.0, 0.0), 85);
}


TEST(HoI4World_CountryStabilityTests, StabilityFallsWithMilitancy)
{
	EXPECT_EQ(HoI4::convertStability(0.5, 2.5), 58);
	EXPECT_EQ(HoI4::convertStability(0.5, 5.0), 50);
	EXPECT_EQ(HoI4::convertStability(0.5, 10.0), 35);
}


TEST(HoI4World_CountryStabilityTests, OutOfRangeInputsAreClamped)
{
	EXPECT_EQ(HoI4::convertStability(2.0, -5.0), 85);
	EXPECT_EQ(HoI4::convertStability(-1.0, 20.0), 15);
}
