#include "external/common_items/external/googletest/googlemock/include/gmock/gmock-matchers.h"
#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/Names/Names.h"



TEST(HoI4World_Names_NamesTests, CulturesWithEnoughSurnamesAreUnchanged)
{
	std::map<std::string, std::vector<std::string>> surnames{
		 {"culture_one", {"One", "Two"}},
		 {"culture_two", {"Three", "Four"}},
	};

	HoI4::Names::Factory::supplementSurnames(surnames, {{"group", {"culture_one", "culture_two"}}}, 2);

	EXPECT_THAT(surnames,
		 testing::UnorderedElementsAre(testing::Pair("culture_one", testing::ElementsAre("One", "Two")),
			  testing::Pair("culture_two", testing::ElementsAre("Three", "Four"))));
}


TEST(HoI4World_Names_NamesTests, CulturesWithTooFewSurnamesGetThoseOfTheirCultureGroup)
{
	std::map<std::string, std::vector<std::string>> surnames{
		 {"culture_one", {"One"}},
		 {"culture_two", {"One", "Two"}},
		 {"culture_three", {"Three"}},
		 {"other_culture", {"Other"}},
	};

	HoI4::Names::Factory::supplementSurnames(surnames,
		 {{"group", {"culture_one", "culture_two", "culture_three"}}, {"other_group", {"other_culture"}}},
		 2);

	EXPECT_THAT(surnames,
		 testing::UnorderedElementsAre(testing::Pair("culture_one", testing::ElementsAre("One", "Two", "Three")),
			  testing::Pair("culture_two", testing::ElementsAre("One", "Two")),
			  testing::Pair("culture_three", testing::ElementsAre("Three", "One", "Two")),
			  testing::Pair("other_culture", testing::ElementsAre("Other"))));
}


TEST(HoI4World_Names_NamesTests, CulturesWithoutSurnamesGetThoseOfTheirCultureGroup)
{
	std::map<std::string, std::vector<std::string>> surnames{
		 {"culture_two", {"One", "Two"}},
	};

	HoI4::Names::Factory::supplementSurnames(surnames, {{"group", {"culture_one", "culture_two"}}}, 1);

	EXPECT_THAT(surnames,
		 testing::UnorderedElementsAre(testing::Pair("culture_one", testing::ElementsAre("One", "Two")),
			  testing::Pair("culture_two", testing::ElementsAre("One", "Two"))));
}
