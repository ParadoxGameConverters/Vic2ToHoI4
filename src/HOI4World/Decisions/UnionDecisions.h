#ifndef SRC_HOI4_WORLD_DECISIONS_UNION_DECISIONS_H
#define SRC_HOI4_WORLD_DECISIONS_UNION_DECISIONS_H



#include "src/HOI4World/Countries/UnionCountry.h"
#include "src/HOI4World/Decisions/Decision.h"
#include "src/HOI4World/Decisions/DecisionsFile.h"
#include "src/HOI4World/States/HoI4State.h"
#include <map>
#include <set>
#include <string>
#include <vector>



namespace HoI4
{

class UnionDecisions: public DecisionsFile
{
  public:
	void updateDecisions(const std::vector<UnionCountry>& union_countries,
		 const std::map<int, State>& states,
		 const std::set<std::string>& existing_tags);
};


// The states in which at least one of the union's cultures is a major culture
[[nodiscard]] std::set<int> IdentifyUnionStates(const std::set<std::string>& union_cultures,
	 const std::map<int, State>& states);

// A decision for a country of the union's cultures to form the union once it controls three quarters of the union
// states
[[nodiscard]] decision CreateUnionDecision(const UnionCountry& union_country,
	 const std::set<int>& union_states,
	 bool hoi4_tag_exists);

} // namespace HoI4



#endif // SRC_HOI4_WORLD_DECISIONS_UNION_DECISIONS_H
