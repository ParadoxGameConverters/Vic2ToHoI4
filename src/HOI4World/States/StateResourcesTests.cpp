#include "external/common_items/external/googletest/googlemock/include/gmock/gmock-matchers.h"
#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/States/StateResources.h"
#include <sstream>



namespace
{

HoI4::DefaultState MakeDefaultState(const std::string& provinces, const std::string& resources)
{
	std::stringstream input;
	input << "= {\n";
	input << "\tprovinces = { " << provinces << " }\n";
	input << "\tresources = { " << resources << " }\n";
	input << "}";
	return HoI4::DefaultState(input);
}


using Amounts = std::map<std::string, int>;

} // namespace


TEST(HoI4World_States_StateResourcesTests, NoDefaultStatesGiveNoResources)
{
	EXPECT_TRUE(HoI4::DistributeDefaultResources({}, {{1, 10}}).empty());
	EXPECT_TRUE(HoI4::DistributeScaledResources({}, {{1, 10}}, {}).empty());
}


TEST(HoI4World_States_StateResourcesTests, DefaultResourcesGoToTheStateWithTheProvinces)
{
	const std::map<int, HoI4::DefaultState> default_states{{1, MakeDefaultState("1 2", "steel = 5 oil = 2")}};

	const auto state_resources = HoI4::DistributeDefaultResources(default_states, {{1, 10}, {2, 10}});

	EXPECT_THAT(state_resources, testing::ElementsAre(testing::Pair(10, Amounts{{"oil", 2}, {"steel", 5}})));
}


TEST(HoI4World_States_StateResourcesTests, DefaultResourcesAreSplitByNumberOfProvinces)
{
	const std::map<int, HoI4::DefaultState> default_states{{1, MakeDefaultState("1 2 3 4", "steel = 8")}};

	const auto state_resources = HoI4::DistributeDefaultResources(default_states, {{1, 10}, {2, 10}, {3, 10}, {4, 20}});

	EXPECT_THAT(state_resources,
		 testing::ElementsAre(testing::Pair(10, Amounts{{"steel", 6}}), testing::Pair(20, Amounts{{"steel", 2}})));
}


TEST(HoI4World_States_StateResourcesTests, SplitDefaultResourcesAddUpToTheDefaultAmount)
{
	const std::map<int, HoI4::DefaultState> default_states{{1, MakeDefaultState("1 2 3", "steel = 10")}};

	const auto state_resources = HoI4::DistributeDefaultResources(default_states, {{1, 10}, {2, 20}, {3, 30}});

	// each state should get 3.33, the one that is left goes to the first of them
	EXPECT_THAT(state_resources,
		 testing::ElementsAre(testing::Pair(10, Amounts{{"steel", 4}}),
			  testing::Pair(20, Amounts{{"steel", 3}}),
			  testing::Pair(30, Amounts{{"steel", 3}})));
}


TEST(HoI4World_States_StateResourcesTests, StatesWithoutAShareGetNoEntry)
{
	const std::map<int, HoI4::DefaultState> default_states{{1, MakeDefaultState("1 2 3 4", "steel = 1")}};

	const auto state_resources = HoI4::DistributeDefaultResources(default_states, {{1, 10}, {2, 10}, {3, 10}, {4, 20}});

	EXPECT_THAT(state_resources, testing::ElementsAre(testing::Pair(10, Amounts{{"steel", 1}})));
}


TEST(HoI4World_States_StateResourcesTests, DefaultResourcesOfSeveralDefaultStatesAreAdded)
{
	const std::map<int, HoI4::DefaultState> default_states{{1, MakeDefaultState("1", "steel = 5")},
		 {2, MakeDefaultState("2", "steel = 7 oil = 1")}};

	const auto state_resources = HoI4::DistributeDefaultResources(default_states, {{1, 10}, {2, 10}});

	EXPECT_THAT(state_resources, testing::ElementsAre(testing::Pair(10, Amounts{{"oil", 1}, {"steel", 12}})));
}


TEST(HoI4World_States_StateResourcesTests, DefaultResourcesOfProvincesInNoStateGoToTheOtherProvinces)
{
	const std::map<int, HoI4::DefaultState> default_states{{1, MakeDefaultState("1 2", "steel = 5")},
		 {2, MakeDefaultState("3", "oil = 4")}};

	const auto state_resources = HoI4::DistributeDefaultResources(default_states, {{1, 10}});

	EXPECT_THAT(state_resources, testing::ElementsAre(testing::Pair(10, Amounts{{"steel", 5}})));
}


TEST(HoI4World_States_StateResourcesTests, ScaledResourcesWithoutWeightsAreTheDefaultResources)
{
	const std::map<int, HoI4::DefaultState> default_states{{1, MakeDefaultState("1 2 3 4", "steel = 8")},
		 {2, MakeDefaultState("5", "oil = 3")}};
	const std::map<int, int> province_to_state_id_map{{1, 10}, {2, 10}, {3, 10}, {4, 20}, {5, 20}};

	const auto state_resources = HoI4::DistributeScaledResources(default_states, province_to_state_id_map, {});

	EXPECT_EQ(state_resources, HoI4::DistributeDefaultResources(default_states, province_to_state_id_map));
}


TEST(HoI4World_States_StateResourcesTests, ScaledResourcesFollowTheWeightsAndKeepTheTotal)
{
	const std::map<int, HoI4::DefaultState> default_states{{1, MakeDefaultState("1", "steel = 10")},
		 {2, MakeDefaultState("2", "steel = 10 oil = 6")}};

	const auto state_resources =
		 HoI4::DistributeScaledResources(default_states, {{1, 10}, {2, 20}}, {{10, 1.5}, {20, 0.5}});

	EXPECT_THAT(state_resources,
		 testing::ElementsAre(testing::Pair(10, Amounts{{"steel", 15}}),
			  testing::Pair(20, Amounts{{"oil", 6}, {"steel", 5}})));
}


TEST(HoI4World_States_StateResourcesTests, ScaledResourcesAreRoundedToTheDefaultTotal)
{
	const std::map<int, HoI4::DefaultState> default_states{{1, MakeDefaultState("1", "steel = 5")},
		 {2, MakeDefaultState("2", "steel = 5")},
		 {3, MakeDefaultState("3", "steel = 5")}};

	const auto state_resources =
		 HoI4::DistributeScaledResources(default_states, {{1, 10}, {2, 20}, {3, 30}}, {{10, 2.0}});

	// 7.5, 3.75 and 3.75 become 7, 4 and 4
	EXPECT_THAT(state_resources,
		 testing::ElementsAre(testing::Pair(10, Amounts{{"steel", 7}}),
			  testing::Pair(20, Amounts{{"steel", 4}}),
			  testing::Pair(30, Amounts{{"steel", 4}})));
}


TEST(HoI4World_States_StateResourcesTests, ScaledResourcesOfProvincesInNoStateGoToTheOtherStates)
{
	const std::map<int, HoI4::DefaultState> default_states{{1, MakeDefaultState("1", "steel = 5")},
		 {2, MakeDefaultState("2", "steel = 5")}};

	const auto state_resources = HoI4::DistributeScaledResources(default_states, {{1, 10}}, {});

	EXPECT_THAT(state_resources, testing::ElementsAre(testing::Pair(10, Amounts{{"steel", 10}})));
}


TEST(HoI4World_States_StateResourcesTests, ScaledResourcesWithOnlyZeroWeightsAreNotGiven)
{
	const std::map<int, HoI4::DefaultState> default_states{{1, MakeDefaultState("1", "steel = 5")}};

	const auto state_resources = HoI4::DistributeScaledResources(default_states, {{1, 10}}, {{10, 0.0}});

	EXPECT_TRUE(state_resources.empty());
}
