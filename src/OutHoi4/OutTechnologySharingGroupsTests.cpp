#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/OutHoi4/OutTechnologySharingGroups.h"
#include <sstream>



TEST(OutHoI4_OutTechnologySharingGroups, GroupIsForTheOverlordAndItsSubjects)
{
	std::stringstream output;
	HoI4::outputTechnologySharingGroup(output, "TAG");

	std::stringstream expected;
	expected << "technology_sharing_group = {\n";
	expected << "\tid = TAG_research\n";
	expected << "\tname = TAG_research_name\n";
	expected << "\tdesc = TAG_research_desc\n";
	expected << "\tpicture = GFX_technology_sharing_default\n";
	expected << "\n";
	expected << "\tresearch_sharing_per_country_bonus = 0.1\n";
	expected << "\n";
	expected << "\tavailable = {\n";
	expected << "\t\tOR = {\n";
	expected << "\t\t\ttag = TAG\n";
	expected << "\t\t\tis_subject_of = TAG\n";
	expected << "\t\t}\n";
	expected << "\t}\n";
	expected << "}\n";

	EXPECT_EQ(output.str(), expected.str());
}
