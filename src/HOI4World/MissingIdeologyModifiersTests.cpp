#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/MissingIdeologyModifiers.h"



TEST(HoI4World_MissingIdeologyModifiersTests, ScriptWithoutTheIdeologiesIsUnchanged)
{
	const std::string script =
		 "trait = {\n"
		 "\tdemocratic_drift = 0.05\n"
		 "\tstability_factor = 0.05\n"
		 "}\n";

	EXPECT_EQ(HoI4::removeIdeologyModifiers(script, {"communism", "fascism"}), script);
}


TEST(HoI4World_MissingIdeologyModifiersTests, DriftAndAcceptanceOfTheIdeologiesAreRemoved)
{
	const std::string script =
		 "trait = {\n"
		 "\tcommunism_drift = 0.03\n"
		 "\tdemocratic_drift = 0.05\n"
		 "\tcommunism_acceptance = -50\n"
		 "\t\tfascism_acceptance = 10 # comment\n"
		 "}\n";

	EXPECT_EQ(HoI4::removeIdeologyModifiers(script, {"communism", "fascism"}),
		 "trait = {\n"
		 "\tdemocratic_drift = 0.05\n"
		 "}\n");
}


TEST(HoI4World_MissingIdeologyModifiersTests, OtherModifiersNamedAfterTheIdeologiesAreKept)
{
	const std::string script =
		 "trait = {\n"
		 "\tanti_communism_drift = 0.03\n"
		 "\tcommunism_minister = yes\n"
		 "}\n";

	EXPECT_EQ(HoI4::removeIdeologyModifiers(script, {"communism"}), script);
}
