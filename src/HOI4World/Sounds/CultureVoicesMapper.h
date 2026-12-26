#ifndef CULTURE_VOICES_MAPPER_H
#define CULTURE_VOICES_MAPPER_H



#include <map>
#include <string>
#include <utility>
#include <vector>



namespace HoI4
{

class CultureVoicesMapper
{
  public:
	class Factory;

	CultureVoicesMapper() = default;
	CultureVoicesMapper(std::map<std::string, std::vector<std::string>> cultures_to_voices,
		 std::map<std::string, std::vector<std::string>> culture_groups_to_voices):
		 cultures_to_voices_(std::move(cultures_to_voices)),
		 culture_groups_to_voices_(std::move(culture_groups_to_voices))
	{
	}

	// The voices of the culture. If it has none, the voices of the culture group.
	[[nodiscard]] std::vector<std::string> getVoices(const std::string& culture, const std::string& cultureGroup) const;

  private:
	std::map<std::string, std::vector<std::string>> cultures_to_voices_;
	std::map<std::string, std::vector<std::string>> culture_groups_to_voices_;
};

} // namespace HoI4



#endif // CULTURE_VOICES_MAPPER_H
