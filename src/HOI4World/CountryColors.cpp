#include "src/HOI4World/CountryColors.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>



namespace
{

constexpr float minimumBrightness = 70.0F; // of 255
constexpr float minimumDistance = 12.0F;	 // between any two colors, of 441
constexpr float relatedDistance = 30.0F;	 // between a subject and its overlord
constexpr int maximumShifts = 24;


float getBrightness(const commonItems::Color& color)
{
	return (299.0F * static_cast<float>(color.r()) + 587.0F * static_cast<float>(color.g()) +
				  114.0F * static_cast<float>(color.b())) /
			 1000.0F;
}


float getDistance(const commonItems::Color& one, const commonItems::Color& two)
{
	const auto red = static_cast<float>(one.r() - two.r());
	const auto green = static_cast<float>(one.g() - two.g());
	const auto blue = static_cast<float>(one.b() - two.b());
	return std::sqrt((red * red) + (green * green) + (blue * blue));
}


bool isUsable(const commonItems::Color& color)
{
	return getBrightness(color) >= minimumBrightness;
}


commonItems::Color brighten(const commonItems::Color& color)
{
	commonItems::Color brightened = color;
	for (int i = 0; i < 20 && !isUsable(brightened); ++i)
	{
		const auto& [hue, saturation, value] = brightened.getHsvComponents();
		brightened = commonItems::Color(std::array{hue, saturation * 0.95F, std::min(1.0F, value + 0.05F)});
	}
	return brightened;
}


// Steps around the original color: alternately lighter and darker, drifting in hue.
commonItems::Color shift(const commonItems::Color& color, const int step)
{
	const auto& [hue, saturation, value] = color.getHsvComponents();
	const float direction = step % 2 == 0 ? 1.0F : -1.0F;
	const auto amount = static_cast<float>((step + 1) / 2);
	float newHue = hue + (direction * 0.02F * amount);
	newHue -= std::floor(newHue);
	const float newValue = std::clamp(value + (direction * 0.07F * amount), 0.35F, 1.0F);
	const float newSaturation = std::clamp(saturation - (0.03F * amount), 0.2F, 1.0F);
	return commonItems::Color(std::array{newHue, newSaturation, newValue});
}


commonItems::Color makeDistinct(const commonItems::Color& color,
	 const std::map<std::string, commonItems::Color>& placedColors,
	 const std::optional<commonItems::Color>& relatedColor = std::nullopt)
{
	const auto isDistinct = [&placedColors, &relatedColor](const commonItems::Color& candidate) {
		if (relatedColor && getDistance(candidate, *relatedColor) < relatedDistance)
		{
			return false;
		}
		return std::ranges::all_of(placedColors, [&candidate](const auto& placed) {
			return getDistance(candidate, placed.second) >= minimumDistance;
		});
	};

	if (isDistinct(color))
	{
		return color;
	}
	for (int step = 1; step <= maximumShifts; ++step)
	{
		if (const commonItems::Color shifted = brighten(shift(color, step)); isDistinct(shifted))
		{
			return shifted;
		}
	}
	return color;
}

} // namespace



std::map<std::string, commonItems::Color> HoI4::adjustCountryColors(
	 const std::map<std::string, CountryColor>& countries)
{
	std::map<std::string, commonItems::Color> placedColors;

	// Countries with a usable color of their own and no overlord keep it if they can, and go first so others are
	// adjusted around them.
	std::vector<std::string> secondPass;
	for (const auto& [tag, country]: countries)
	{
		if (!isUsable(country.color) || country.overlord)
		{
			secondPass.push_back(tag);
			continue;
		}
		placedColors.emplace(tag, makeDistinct(country.color, placedColors));
	}

	for (const std::string& tag: secondPass)
	{
		const CountryColor& country = countries.at(tag);

		std::optional<commonItems::Color> relatedColor;
		if (country.overlord)
		{
			if (const auto overlordColor = placedColors.find(*country.overlord); overlordColor != placedColors.end())
			{
				relatedColor = overlordColor->second;
			}
		}

		placedColors.emplace(tag, makeDistinct(brighten(country.color), placedColors, relatedColor));
	}

	return placedColors;
}
