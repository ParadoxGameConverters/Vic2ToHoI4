#ifndef CULTURE_VOICES_MAPPER_H
#define CULTURE_VOICES_MAPPER_H



#include <set>
#include <string>
#include <vector>



namespace HoI4
{

struct CultureVoicesLink
{
	std::vector<std::string> voices;
	std::set<std::string> cultures;
	std::set<std::string> cultureGroups;
};


class CultureVoicesMapper
{
  public:
	class Factory;

	CultureVoicesMapper() = default;
	explicit CultureVoicesMapper(std::vector<CultureVoicesLink> links): links(std::move(links)) {}

	// The voices of every link naming the culture. If none do, the voices of every link naming the culture group.
	[[nodiscard]] std::vector<std::string> getVoices(const std::string& culture, const std::string& cultureGroup) const;

  private:
	std::vector<CultureVoicesLink> links;
};

} // namespace HoI4



#endif // CULTURE_VOICES_MAPPER_H
