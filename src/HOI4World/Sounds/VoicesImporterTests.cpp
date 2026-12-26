#include "external/common_items/external/googletest/googlemock/include/gmock/gmock-matchers.h"
#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/Sounds/VoicesImporter.h"



TEST(HoI4World_Sounds_VoicesImporter, SoundFoldersIncludeDlcsAndTheConverter)
{
	const std::filesystem::path hoi4Folder = "Sounds/hoi4_folder";

	EXPECT_THAT(HoI4::getSoundFolders(hoi4Folder),
		 testing::ElementsAre(hoi4Folder / "sound",
			  hoi4Folder / "integrated_dlc" / "dlc_one" / "sound",
			  hoi4Folder / "dlc" / "dlc_two" / "sound",
			  std::filesystem::path("blankmod/sound")));
}


TEST(HoI4World_Sounds_VoicesImporter, NoFoldersMeansNoVoices)
{
	EXPECT_TRUE(HoI4::importVoices({}).empty());
}


TEST(HoI4World_Sounds_VoicesImporter, InfantryVoicesAreImported)
{
	const std::filesystem::path hoi4Folder = "Sounds/hoi4_folder";

	const HoI4::Voices voices = HoI4::importVoices({
		 hoi4Folder / "sound",
		 hoi4Folder / "integrated_dlc" / "dlc_one" / "sound",
		 hoi4Folder / "dlc" / "dlc_two" / "sound",
		 hoi4Folder / "missing_folder",
	});

	EXPECT_THAT(voices,
		 testing::UnorderedElementsAre(
			  testing::Pair("GER",
					testing::UnorderedElementsAre(
						 testing::Pair("infantry_idle", testing::ElementsAre("de_Idle_001", "de_Idle_002")),
						 testing::Pair("infantry_retreat", testing::ElementsAre("de_Retreat_001")))),
			  testing::Pair("SIA",
					testing::UnorderedElementsAre(testing::Pair("infantry_idle", testing::ElementsAre("sia_idle_001"))))));
}
