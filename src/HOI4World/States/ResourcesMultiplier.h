#ifndef SRC_HOI4WORLD_STATES_RESOURCES_MULTIPLIER_H
#define SRC_HOI4WORLD_STATES_RESOURCES_MULTIPLIER_H



#include "src/Configuration.h"



namespace HoI4
{

// Fits the multiplier a country has from its technologies, from 0 to 1, to the resources option:
// always 1 for all, unchanged for converted, and from 0.5 to 1.5 for scaled
[[nodiscard]] float AdjustResourcesMultiplier(float technologies_multiplier, resourcesOptions resources_option);

} // namespace HoI4



#endif // SRC_HOI4WORLD_STATES_RESOURCES_MULTIPLIER_H
