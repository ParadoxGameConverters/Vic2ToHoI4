#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/HoI4Localisation.h"



TEST(HoI4World_HoI4LocalisationTests, CopyFocusLocalisationsFallsBackToEnglishForMissingDescription)
{
	HoI4::Localisation localisation({},
		 {},
		 {},
		 {{"english", {{"WarPlan", "War Plan [$TARGET.GetName]"}, {"WarPlan_desc", "Plan against [$TARGET.GetName]."}}},
			  {"german", {{"WarPlan", "Kriegsplan [$TARGET.GetName]"}}}},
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

	const auto& german = localisation.getNewFocuses().at("german");
	EXPECT_EQ(german.at("WarPlanSOV"), "Kriegsplan [$TARGET.GetName]");
	EXPECT_EQ(german.at("WarPlanSOV_desc"), "Plan against [$TARGET.GetName].");
}


TEST(HoI4World_HoI4LocalisationTests, CopyFocusLocalisationsFallsBackToEnglishForMissingLanguage)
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

	const auto& polish = localisation.getNewFocuses().at("polish");
	EXPECT_EQ(polish.at("WarPlanSOV"), "War Plan [$TARGET.GetName]");
	EXPECT_EQ(polish.at("WarPlanSOV_desc"), "Plan against [$TARGET.GetName].");
}


TEST(HoI4World_HoI4LocalisationTests, CopyFocusLocalisationsKeepsTranslatedDescription)
{
	HoI4::Localisation localisation({},
		 {},
		 {},
		 {{"english", {{"WarPlan", "War Plan"}, {"WarPlan_desc", "English description"}}},
			  {"german", {{"WarPlan", "Kriegsplan"}, {"WarPlan_desc", "Deutsche Beschreibung"}}}},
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

	EXPECT_EQ(localisation.getNewFocuses().at("german").at("WarPlanSOV_desc"), "Deutsche Beschreibung");
}
