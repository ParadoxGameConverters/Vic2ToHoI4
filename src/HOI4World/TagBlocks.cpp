#include "src/HOI4World/TagBlocks.h"
#include <cctype>



namespace
{

bool isKeyCharacter(const char character)
{
	return std::isalnum(static_cast<unsigned char>(character)) || character == '_';
}


bool isTag(const std::string& key)
{
	if (key.size() != 3 || !std::isupper(static_cast<unsigned char>(key[0])))
	{
		return false;
	}

	for (const auto character: key)
	{
		if (!std::isupper(static_cast<unsigned char>(character)) && !std::isdigit(static_cast<unsigned char>(character)))
		{
			return false;
		}
	}

	return true;
}

} // namespace



std::string HoI4::removeBlocksOfMissingTags(const std::string& script, const std::set<std::string>& tags)
{
	std::string cleanedScript;
	size_t copiedUntil = 0;

	int depth = 0;
	std::string key;
	size_t keyStart = 0;
	bool removingBlock = false;
	size_t removalStart = 0;

	size_t position = 0;
	while (position < script.size())
	{
		const auto character = script[position];
		if (character == '#')
		{
			while (position < script.size() && script[position] != '\n')
			{
				++position;
			}
			continue;
		}
		if (character == '"')
		{
			++position;
			while (position < script.size() && script[position] != '"')
			{
				++position;
			}
			++position;
			continue;
		}
		if (depth == 0 && isKeyCharacter(character))
		{
			keyStart = position;
			while (position < script.size() && isKeyCharacter(script[position]))
			{
				++position;
			}
			key = script.substr(keyStart, position - keyStart);
			continue;
		}

		if (character == '{')
		{
			if (depth == 0 && isTag(key) && !tags.contains(key))
			{
				removingBlock = true;
				removalStart = keyStart;
			}
			++depth;
		}
		else if (character == '}')
		{
			--depth;
			if (depth == 0 && removingBlock)
			{
				// take the rest of the line along, unless something else is on it
				auto removalEnd = position + 1;
				while (removalEnd < script.size() && (script[removalEnd] == ' ' || script[removalEnd] == '\t'))
				{
					++removalEnd;
				}
				if (removalEnd < script.size() && script[removalEnd] == '\r')
				{
					++removalEnd;
				}
				if (removalEnd < script.size() && script[removalEnd] == '\n')
				{
					++removalEnd;
				}
				else
				{
					removalEnd = position + 1;
				}

				cleanedScript += script.substr(copiedUntil, removalStart - copiedUntil);
				copiedUntil = removalEnd;
				removingBlock = false;
			}
			if (depth == 0)
			{
				key.clear();
			}
		}
		++position;
	}
	cleanedScript += script.substr(copiedUntil);

	return cleanedScript;
}
