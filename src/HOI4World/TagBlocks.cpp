#include "src/HOI4World/TagBlocks.h"
#include <cctype>
#include <vector>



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


size_t skipComment(const std::string& script, size_t position)
{
	while (position < script.size() && script[position] != '\n')
	{
		++position;
	}
	return position;
}


size_t skipQuote(const std::string& script, size_t position)
{
	++position;
	while (position < script.size() && script[position] != '"')
	{
		++position;
	}
	return position + 1;
}


size_t skipKey(const std::string& script, size_t position)
{
	while (position < script.size() && isKeyCharacter(script[position]))
	{
		++position;
	}
	return position;
}


struct TopLevelBlock
{
	std::string key;
	size_t start = 0; // where the key starts
	size_t end = 0;	// where the closing brace is
};


std::vector<TopLevelBlock> findTopLevelBlocks(const std::string& script)
{
	std::vector<TopLevelBlock> blocks;

	int depth = 0;
	std::string key;
	size_t keyStart = 0;

	size_t position = 0;
	while (position < script.size())
	{
		const auto character = script[position];
		if (character == '#')
		{
			position = skipComment(script, position);
			continue;
		}
		if (character == '"')
		{
			position = skipQuote(script, position);
			continue;
		}
		if (depth == 0 && isKeyCharacter(character))
		{
			keyStart = position;
			position = skipKey(script, position);
			key = script.substr(keyStart, position - keyStart);
			continue;
		}

		if (character == '{')
		{
			++depth;
		}
		else if (character == '}')
		{
			--depth;
			if (depth == 0)
			{
				blocks.push_back({key, keyStart, position});
				key.clear();
			}
		}
		++position;
	}

	return blocks;
}


// take the rest of the line along, unless something else is on it
size_t findEndOfRemoval(const std::string& script, const size_t blockEnd)
{
	auto removalEnd = blockEnd + 1;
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
		return removalEnd + 1;
	}

	return blockEnd + 1;
}

} // namespace



std::string HoI4::removeBlocksOfMissingTags(const std::string& script, const std::set<std::string>& tags)
{
	std::string cleanedScript;
	size_t copiedUntil = 0;

	for (const auto& block: findTopLevelBlocks(script))
	{
		if (!isTag(block.key) || tags.contains(block.key))
		{
			continue;
		}

		cleanedScript += script.substr(copiedUntil, block.start - copiedUntil);
		copiedUntil = findEndOfRemoval(script, block.end);
	}
	cleanedScript += script.substr(copiedUntil);

	return cleanedScript;
}
