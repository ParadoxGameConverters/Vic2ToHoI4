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


TEST(HoI4World_HoI4LocalisationTests, UpdateLocalisationTextReplacesEveryOccurrence)
{
	HoI4::Localisation localisation({},
		 {},
		 {},
		 {},
		 {{"french", {{"WarPlanSOV", "Plan de guerre contre [$TARGET.GetLeLaLNP] [$TARGET.GetName]"}}}},
		 {},
		 {},
		 {},
		 {},
		 {},
		 {},
		 {},
		 {});

	localisation.updateLocalisationText("WarPlanSOV", "$TARGET", "SOV");

	EXPECT_EQ(localisation.getNewFocuses().at("french").at("WarPlanSOV"),
		 "Plan de guerre contre [SOV.GetLeLaLNP] [SOV.GetName]");
}


TEST(HoI4World_HoI4LocalisationTests, UpdateLocalisationTextHandlesReplacementContainingTheOldText)
{
	HoI4::Localisation
		 localisation({}, {}, {}, {}, {{"english", {{"key", "$TARGET and $TARGET"}}}}, {}, {}, {}, {}, {}, {}, {}, {});

	localisation.updateLocalisationText("key", "$TARGET", "$TARGET_X");

	EXPECT_EQ(localisation.getNewFocuses().at("english").at("key"), "$TARGET_X and $TARGET_X");
}
