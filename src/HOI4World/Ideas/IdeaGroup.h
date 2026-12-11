#ifndef HOI4_IDEA_GROUP_H
#define HOI4_IDEA_GROUP_H



#include "external/common_items/ConvenientParser.h"
#include "src/HOI4World/Ideas/Idea.h"
#include <optional>
#include <vector>



namespace HoI4
{

class IdeaGroup: commonItems::parser
{
  public:
	IdeaGroup(std::string ideaGroupName, std::istream& theStream);

	[[nodiscard]] std::string getName() const { return name; }
	[[nodiscard]] std::optional<Idea> getIdea(const std::string& ideaName) const;
	[[nodiscard]] auto getIdeas() const { return ideas; }
	// The ideas of the group as ideas that no country can see or take. They keep references to the ideas valid when the
	// ideas themselves are not in the game.
	[[nodiscard]] IdeaGroup getHiddenIdeas() const;

	void replaceIdea(const Idea& newIdea);

	friend std::ostream& operator<<(std::ostream& outStream, const IdeaGroup& outIdeaGroup);

  private:
	std::string name;

	bool law = false;
	bool designer = false;
	bool useListView = false;

	std::vector<Idea> ideas;
};

} // namespace HoI4



#endif // HOI4_IDEA_GROUP_H