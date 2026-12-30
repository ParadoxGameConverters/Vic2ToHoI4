#include "src/HOI4World/States/ResourcesMultiplier.h"
#include <utility>



float HoI4::AdjustResourcesMultiplier(float technologies_multiplier, resourcesOptions resources_option)
{
	constexpr float scaled_minimum = 0.5F;

	switch (resources_option)
	{
		case resourcesOptions::all:
			return 1.0F;
		case resourcesOptions::scaled:
			return scaled_minimum + technologies_multiplier;
		case resourcesOptions::converted:
			return technologies_multiplier;
	}

	std::unreachable();
}
