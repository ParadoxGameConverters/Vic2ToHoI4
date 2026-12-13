#include "external/common_items/external/googletest/googletest/include/gtest/gtest.h"
#include "src/HOI4World/LastElection.h"



TEST(HoI4World_LastElectionTests, ElectionInTheLastTermIsUnchanged)
{
	EXPECT_EQ(HoI4::convertLastElection(date("1935.6.1")), date("1935.6.1"));
	EXPECT_EQ(HoI4::convertLastElection(date("1932.1.2")), date("1932.1.2"));
	EXPECT_EQ(HoI4::convertLastElection(date("1936.1.1")), date("1936.1.1"));
}


TEST(HoI4World_LastElectionTests, OldElectionMovesByWholeTermsIntoTheLastTerm)
{
	EXPECT_EQ(HoI4::convertLastElection(date("1902.10.3")), date("1934.10.3"));
	EXPECT_EQ(HoI4::convertLastElection(date("1904.3.29")), date("1932.3.29"));
	EXPECT_EQ(HoI4::convertLastElection(date("1931.6.1")), date("1935.6.1"));
}


TEST(HoI4World_LastElectionTests, ElectionOnTheFirstOfJanuaryMovesToTheStart)
{
	EXPECT_EQ(HoI4::convertLastElection(date("1836.1.1")), date("1936.1.1"));
	EXPECT_EQ(HoI4::convertLastElection(date("1932.1.1")), date("1936.1.1"));
}


TEST(HoI4World_LastElectionTests, ElectionAfterTheStartMovesBackIntoTheLastTerm)
{
	EXPECT_EQ(HoI4::convertLastElection(date("1942.11.6")), date("1934.11.6"));
}


TEST(HoI4World_LastElectionTests, DefaultDateMovesIntoTheLastTerm)
{
	EXPECT_EQ(HoI4::convertLastElection(date("1.1.1")), date("1933.1.1"));
}
