#ifndef CULTURE_VOICES_MAPPER_FACTORY_H
#define CULTURE_VOICES_MAPPER_FACTORY_H



#include "external/common_items/ConvenientParser.h"
#include "src/HOI4World/Sounds/CultureVoicesMapper.h"
#include <map>
#include <memory>
#include <string>
#include <vector>



namespace HoI4
{

// A culture or culture group gets the voices of every link naming it, without duplicates.
class CultureVoicesMapper::Factory: commonItems::parser
{
  public:
	Factory();
	std::unique_ptr<CultureVoicesMapper> getMapper();

  private:
	commonItems::parser linkParser;
	std::vector<std::string> link_voices_;
	std::vector<std::string> link_cultures_;
	std::vector<std::string> link_culture_groups_;

	std::map<std::string, std::vector<std::string>> cultures_to_voices_;
	std::map<std::string, std::vector<std::string>> culture_groups_to_voices_;
};

} // namespace HoI4



#endif // CULTURE_VOICES_MAPPER_FACTORY_H
