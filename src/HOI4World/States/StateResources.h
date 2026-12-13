#ifndef SRC_HOI4WORLD_STATES_STATE_RESOURCES_H
#define SRC_HOI4WORLD_STATES_STATE_RESOURCES_H



#include "src/HOI4World/States/DefaultState.h"
#include <map>
#include <string>



namespace HoI4
{

// the amounts of resources in states, by the id of the state and the name of the resource
using StateResources = std::map<int, std::map<std::string, int>>;


// Gives the states the resources of the default states. The resources of a default state go to the states that hold
// its provinces, by the number of provinces each of them holds, and they add up to the amount in the default state.
[[nodiscard]] StateResources DistributeDefaultResources(const std::map<int, DefaultState>& default_states,
	 const std::map<int, int>& province_to_state_id_map);

// Like DistributeDefaultResources, but a default state gives more or less than its own amount, by the weights of the
// states that hold its provinces (1 for a state without a weight), and those states share it by their weights as well.
// All amounts are scaled so that the total of each resource is the total in the default states.
[[nodiscard]] StateResources DistributeScaledResources(const std::map<int, DefaultState>& default_states,
	 const std::map<int, int>& province_to_state_id_map,
	 const std::map<int, double>& state_weights);

} // namespace HoI4



#endif // SRC_HOI4WORLD_STATES_STATE_RESOURCES_H
