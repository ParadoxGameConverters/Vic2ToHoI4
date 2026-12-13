#ifndef CULTURE_VOICES_MAPPER_H
#define CULTURE_VOICES_MAPPER_H



#include <map>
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
	// combines the voices of the links for every culture and culture group they name, without duplicates
	explicit CultureVoicesMapper(const std::vector<CultureVoicesLink>& links);

	// The voices of every link naming the culture. If none do, the voices of every link naming the culture group.
	[[nodiscard]] std::vector<std::string> getVoices(const std::string& culture, const std::string& cultureGroup) const;

  private:
	std::map<std::string, std::vector<std::string>> cultures_to_voices_;
	std::map<std::string, std::vector<std::string>> culture_groups_to_voices_;
};

} // namespace HoI4



#endif // CULTURE_VOICES_MAPPER_H
