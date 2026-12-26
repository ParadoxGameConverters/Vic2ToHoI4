#include "external/common_items/external/googletest/googlemock/include/gmock/gmock-matchers.h"
#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/Ideologies/IdeologyTokens.h"



TEST(HoI4World_Ideologies_IdeologyTokensTests, NoTokensAreImportedWithoutTheFolder)
{
	EXPECT_TRUE(HoI4::ImportSynchronizedTokens("Ideologies/missing_folder").empty());
}


TEST(HoI4World_Ideologies_IdeologyTokensTests, TokensAreImportedWithoutCommentsAndEmptyLines)
{
	EXPECT_THAT(HoI4::ImportSynchronizedTokens("Ideologies/hoi4_folder"),
		 testing::UnorderedElementsAre("coal", "communism", "democratic", "fascism", "neutrality"));
}


TEST(HoI4World_Ideologies_IdeologyTokensTests, MajorIdeologiesTheGameDoesNotSynchronizeGetTokens)
{
	EXPECT_THAT(HoI4::GetIdeologyTokens({"absolutist", "democratic", "radical"},
						 {"coal", "communism", "democratic", "fascism", "neutrality"}),
		 testing::UnorderedElementsAre("absolutist", "radical"));
}


TEST(HoI4World_Ideologies_IdeologyTokensTests, IdeologiesThatAreNotMajorGetNoTokens)
{
	EXPECT_THAT(HoI4::GetIdeologyTokens({"absolutist", "democratic"}, {"democratic"}),
		 testing::UnorderedElementsAre("absolutist"));
}


TEST(HoI4World_Ideologies_IdeologyTokensTests, NoTokensWhenTheGameSynchronizesAllMajorIdeologies)
{
	EXPECT_TRUE(HoI4::GetIdeologyTokens({"communism", "democratic"}, {"communism", "democratic", "fascism"}).empty());
}
