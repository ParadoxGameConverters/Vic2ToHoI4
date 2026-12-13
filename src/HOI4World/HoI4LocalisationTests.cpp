#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/HoI4Localisation.h"



TEST(HoI4World_HoI4LocalisationTests, CopyFocusLocalisationsFallsBackToEnglishForKorean)
{
	HoI4::Localisation localisation({},
		 {},
		 {},
		 {{"english", {{"WarPlan", "War Plan [$TARGET.GetName]"}, {"WarPlan_desc", "Plan against [$TARGET.GetName]."}}}},
		 {},
		 {},
		 {},
		 {},
		 {},
		 {},
		 {},
		 {},
		 {});

	localisation.copyFocusLocalisations("WarPlan", "WarPlanSOV", false);

	const auto& korean = localisation.getNewFocuses().at("korean");
	EXPECT_EQ(korean.at("WarPlanSOV"), "War Plan [$TARGET.GetName]");
	EXPECT_EQ(korean.at("WarPlanSOV_desc"), "Plan against [$TARGET.GetName].");
}
