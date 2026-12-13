#include "external/common_items/external/googletest/googlemock/include/gmock/gmock-matchers.h"
#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/Countries/UnionCountry.h"
#include "src/HOI4World/Decisions/UnionDecisions.h"
#include "src/HOI4World/States/HoI4State.h"
#include "src/Mappers/Country/CountryMapperBuilder.h"
#include "src/OutHoi4/Decisions/OutDecision.h"
#include "src/V2World/Countries/CountryBuilder.h"
#include "src/V2World/Culture/CultureGroups.h"
#include "src/V2World/States/StateBuilder.h"
#include <sstream>



namespace
{

HoI4::UnionCountry CreateUnionCountry(const std::set<std::string>& cultures)
{
	const auto vic2_country = Vic2::Country::Builder{}.SetTag("TAG").Build();
	const Vic2::CultureGroups culture_groups({}, {{"TAG", cultures}});
	const auto country_mapper = Mappers::CountryMapper::Builder{}.addMapping("TAG", "HOI").Build();

	return {*vic2_country, culture_groups, *country_mapper};
}


HoI4::State CreateState(int state_id, const std::set<std::string>& major_cultures)
{
	const auto source_state = *Vic2::State::Builder().build();
	HoI4::State state(source_state, state_id, "OWN");
	state.setMajorCultures(major_cultures);

	return state;
}

} // namespace



TEST(HoI4World_Decisions_UnionDecisionsTests, UnionStatesHaveAMajorUnionCulture)
{
	const auto union_country = CreateUnionCountry({"culture_one", "culture_two"});
	const std::map<int, HoI4::State> states{{1, CreateState(1, {"culture_one"})},
		 {2, CreateState(2, {"other_culture", "culture_two"})},
		 {3, CreateState(3, {"other_culture"})},
		 {4, CreateState(4, {})}};

	EXPECT_THAT(HoI4::GetUnionStates(union_country, states), testing::ElementsAre(1, 2));
}


TEST(HoI4World_Decisions_UnionDecisionsTests, UnionDecisionNeedsThreeQuartersOfUnionStates)
{
	const auto union_country = CreateUnionCountry({"culture_one", "culture_two"});

	std::stringstream output;
	output << HoI4::CreateUnionDecision(union_country, {1, 2, 3, 4, 5}, true);

	std::stringstream expected_output;
	expected_output << "\n";
	expected_output << "\tform_HOI_union = {\n";
	expected_output << "\n";
	expected_output << "\t\ticon = generic_nationalism\n";
	expected_output << "\n";
	expected_output << "\t\tallowed = {\n";
	expected_output << "\t\t\tNOT = { original_tag = HOI }\n";
	expected_output << "\t\t}\n";
	expected_output << "\n";
	expected_output << "\t\thighlight_states = {\n";
	expected_output << "\t\t\thighlight_states_trigger = {\n";
	expected_output << "\t\t\t\tOR = {\n";
	expected_output << "\t\t\t\t\thas_state_flag = major_culture_culture_one_flag\n";
	expected_output << "\t\t\t\t\thas_state_flag = major_culture_culture_two_flag\n";
	expected_output << "\t\t\t\t}\n";
	expected_output << "\t\t\t}\n";
	expected_output << "\t\t}\n";
	expected_output << "\n";
	expected_output << "\t\tavailable = {\n";
	expected_output << "\t\t\tNOT = {\n";
	expected_output << "\t\t\t\tany_other_country = { has_cosmetic_tag = HOI_union }\n";
	expected_output << "\t\t\t}\n";
	expected_output << "\t\t\tHOI = { exists = no }\n";
	expected_output << "\t\t\tcustom_trigger_tooltip = {\n";
	expected_output << "\t\t\t\ttooltip = form_union_states_tt\n";
	expected_output << "\t\t\t\tcount_triggers = {\n";
	expected_output << "\t\t\t\t\tamount = 4\n";
	expected_output << "\t\t\t\t\t1 = { is_controlled_by = ROOT }\n";
	expected_output << "\t\t\t\t\t2 = { is_controlled_by = ROOT }\n";
	expected_output << "\t\t\t\t\t3 = { is_controlled_by = ROOT }\n";
	expected_output << "\t\t\t\t\t4 = { is_controlled_by = ROOT }\n";
	expected_output << "\t\t\t\t\t5 = { is_controlled_by = ROOT }\n";
	expected_output << "\t\t\t\t}\n";
	expected_output << "\t\t\t}\n";
	expected_output << "\t\t}\n";
	expected_output << "\n";
	expected_output << "\t\tvisible = {\n";
	expected_output << "\t\t\tOR = {\n";
	expected_output << "\t\t\t\thas_idea = culture_culture_one\n";
	expected_output << "\t\t\t\thas_idea = culture_culture_two\n";
	expected_output << "\t\t\t}\n";
	expected_output << "\t\t\tNOT = { has_cosmetic_tag = HOI_union }\n";
	expected_output << "\t\t}\n";
	expected_output << "\n";
	expected_output << "\t\tfire_only_once = yes\n";
	expected_output << "\n";
	expected_output << "\t\tcost = 50\n";
	expected_output << "\n";
	expected_output << "\t\tcomplete_effect = {\n";
	expected_output << "\t\t\tset_cosmetic_tag = HOI_union\n";
	expected_output << "\t\t\tevery_state = {\n";
	expected_output << "\t\t\t\tlimit = {\n";
	expected_output << "\t\t\t\t\tOR = {\n";
	expected_output << "\t\t\t\t\t\thas_state_flag = major_culture_culture_one_flag\n";
	expected_output << "\t\t\t\t\t\thas_state_flag = major_culture_culture_two_flag\n";
	expected_output << "\t\t\t\t\t}\n";
	expected_output << "\t\t\t\t}\n";
	expected_output << "\t\t\t\tadd_core_of = ROOT\n";
	expected_output << "\t\t\t}\n";
	expected_output << "\t\t}\n";
	expected_output << "\n";
	expected_output << "\t\tai_will_do = {\n";
	expected_output << "\t\t\tbase = 10\n";
	expected_output << "\t\t}\n";
	expected_output << "\t}";
	EXPECT_EQ(output.str(), expected_output.str());
}


TEST(HoI4World_Decisions_UnionDecisionsTests, UnionDecisionSkipsUnionTagChecksWhenTagDoesNotExist)
{
	const auto union_country = CreateUnionCountry({"culture_one"});

	std::stringstream output;
	output << HoI4::CreateUnionDecision(union_country, {1}, false);

	EXPECT_THAT(output.str(), testing::Not(testing::HasSubstr("allowed")));
	EXPECT_THAT(output.str(), testing::Not(testing::HasSubstr("HOI = { exists = no }")));
	EXPECT_THAT(output.str(), testing::HasSubstr("\t\t\t\t\tamount = 1\n"));
}


TEST(HoI4World_Decisions_UnionDecisionsTests, UnionDecisionsAreInFormableNationsCategory)
{
	const auto union_country = CreateUnionCountry({"culture_one"});
	const std::map<int, HoI4::State> states{{1, CreateState(1, {"culture_one"})}};

	HoI4::UnionDecisions union_decisions;
	union_decisions.updateDecisions({union_country}, states, {"HOI"});

	ASSERT_EQ(union_decisions.getDecisions().size(), 1);
	EXPECT_EQ(union_decisions.getDecisions()[0].getName(), "formable_nations");
	ASSERT_EQ(union_decisions.getDecisions()[0].getDecisions().size(), 1);
	EXPECT_EQ(union_decisions.getDecisions()[0].getDecisions()[0].getName(), "form_HOI_union");
}


TEST(HoI4World_Decisions_UnionDecisionsTests, UnionsWithoutStatesGetNoDecisions)
{
	const auto union_country = CreateUnionCountry({"culture_one"});
	const std::map<int, HoI4::State> states{{1, CreateState(1, {"other_culture"})}};

	HoI4::UnionDecisions union_decisions;
	union_decisions.updateDecisions({union_country}, states, {"HOI"});

	EXPECT_TRUE(union_decisions.getDecisions().empty());
}


TEST(HoI4World_Decisions_UnionDecisionsTests, UnionsWithoutCulturesGetNoDecisions)
{
	const auto union_country = CreateUnionCountry({});
	const std::map<int, HoI4::State> states{{1, CreateState(1, {"culture_one"})}};

	HoI4::UnionDecisions union_decisions;
	union_decisions.updateDecisions({union_country}, states, {"HOI"});

	EXPECT_TRUE(union_decisions.getDecisions().empty());
}
