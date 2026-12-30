#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/States/ResourcesMultiplier.h"



TEST(HoI4World_States_ResourcesMultiplierTests, AllResourcesIgnoreTheTechnologies)
{
	EXPECT_FLOAT_EQ(HoI4::AdjustResourcesMultiplier(0.0F, resourcesOptions::all), 1.0F);
	EXPECT_FLOAT_EQ(HoI4::AdjustResourcesMultiplier(0.45F, resourcesOptions::all), 1.0F);
	EXPECT_FLOAT_EQ(HoI4::AdjustResourcesMultiplier(1.0F, resourcesOptions::all), 1.0F);
}


TEST(HoI4World_States_ResourcesMultiplierTests, ConvertedResourcesFollowTheTechnologies)
{
	EXPECT_FLOAT_EQ(HoI4::AdjustResourcesMultiplier(0.0F, resourcesOptions::converted), 0.0F);
	EXPECT_FLOAT_EQ(HoI4::AdjustResourcesMultiplier(0.45F, resourcesOptions::converted), 0.45F);
	EXPECT_FLOAT_EQ(HoI4::AdjustResourcesMultiplier(1.0F, resourcesOptions::converted), 1.0F);
}


TEST(HoI4World_States_ResourcesMultiplierTests, ScaledResourcesGoFromHalfToOneAndAHalf)
{
	EXPECT_FLOAT_EQ(HoI4::AdjustResourcesMultiplier(0.0F, resourcesOptions::scaled), 0.5F);
	EXPECT_FLOAT_EQ(HoI4::AdjustResourcesMultiplier(0.45F, resourcesOptions::scaled), 0.95F);
	EXPECT_FLOAT_EQ(HoI4::AdjustResourcesMultiplier(1.0F, resourcesOptions::scaled), 1.5F);
}
