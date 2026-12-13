#include "external/common_items/external/googletest/googlemock/include/gmock/gmock-matchers.h"
#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/Doctrines/IdeologicalSubdoctrines.h"



TEST(HoI4World_Doctrines_IdeologicalSubdoctrinesTests, ItemsCanBeImported)
{
	const auto ideological_subdoctrines = HoI4::ImportIdeologicalSubdoctrines();

	EXPECT_THAT(ideological_subdoctrines,
		 testing::UnorderedElementsAre(testing::Pair("test_ideology",
													  "\tblock_one = {\n"
													  "\t\tfoo\n"
													  "\t}\n"
													  "\n"
													  "\tblock_two = {\n"
													  "\t\tbar\n"
													  "\t}"),
			  testing::Pair("another_ideology",
					"\tblock_three = {\n"
					"\t\tbaz\n"
					"\t}")));
}