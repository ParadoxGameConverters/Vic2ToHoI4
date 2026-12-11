#ifndef CULTURE_VOICES_MAPPER_FACTORY_H
#define CULTURE_VOICES_MAPPER_FACTORY_H



#include "external/common_items/ConvenientParser.h"
#include "src/HOI4World/Sounds/CultureVoicesMapper.h"
#include <memory>



namespace HoI4
{

class CultureVoicesMapper::Factory: commonItems::parser
{
  public:
	Factory();
	std::unique_ptr<CultureVoicesMapper> getMapper();

  private:
	commonItems::parser linkParser;
	CultureVoicesLink link;
	std::vector<CultureVoicesLink> links;
};

} // namespace HoI4



#endif // CULTURE_VOICES_MAPPER_FACTORY_H
