#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/TagBlocks.h"



TEST(HoI4World_TagBlocksTests, ScriptWithOnlyKnownTagsIsUnchanged)
{
	const std::string script =
		 "default = {\n"
		 "\ttank = { icons = { GFX_tank } }\n"
		 "}\n"
		 "GER = {\n"
		 "\ttank = { icons = { GFX_GER_tank } }\n"
		 "}\n";

	EXPECT_EQ(HoI4::removeBlocksOfMissingTags(script, {"GER"}), script);
}


TEST(HoI4World_TagBlocksTests, BlocksOfMissingTagsAreRemoved)
{
	const std::string script =
		 "default = {\n"
		 "\ttank = { icons = { GFX_tank } }\n"
		 "}\n"
		 "CHI = {\n"
		 "\ttank = { icons = { GFX_CHI_tank } }\n"
		 "}\n"
		 "GER = {\n"
		 "\ttank = { icons = { GFX_GER_tank } }\n"
		 "}\n"
		 "D01={ tank = { } }\n";

	EXPECT_EQ(HoI4::removeBlocksOfMissingTags(script, {"GER"}),
		 "default = {\n"
		 "\ttank = { icons = { GFX_tank } }\n"
		 "}\n"
		 "GER = {\n"
		 "\ttank = { icons = { GFX_GER_tank } }\n"
		 "}\n");
}


TEST(HoI4World_TagBlocksTests, OnlyTopLevelBlocksAreRemoved)
{
	const std::string script =
		 "default = {\n"
		 "\tCHI = { icons = { GFX_CHI_tank } }\n"
		 "}\n";

	EXPECT_EQ(HoI4::removeBlocksOfMissingTags(script, {}), script);
}


TEST(HoI4World_TagBlocksTests, KeysThatAreNotTagsAreKept)
{
	const std::string script =
		 "FACTION_ENG = { tank = { } }\n"
		 "europe = { tank = { } }\n"
		 "Ger = { tank = { } }\n";

	EXPECT_EQ(HoI4::removeBlocksOfMissingTags(script, {}), script);
}


TEST(HoI4World_TagBlocksTests, BracesInCommentsAndQuotesAreIgnored)
{
	const std::string script =
		 "CHI = { # }\n"
		 "\tname = \"}\"\n"
		 "}\n"
		 "# CHI = {\n"
		 "default = { }\n";

	EXPECT_EQ(HoI4::removeBlocksOfMissingTags(script, {}),
		 "# CHI = {\n"
		 "default = { }\n");
}


TEST(HoI4World_TagBlocksTests, TextAfterARemovedBlockIsKept)
{
	const std::string script = "CHI = { } default = { }\r\nSAF = { }\r\nGER = { }";

	EXPECT_EQ(HoI4::removeBlocksOfMissingTags(script, {"GER"}), " default = { }\r\nGER = { }");
}
