#ifndef NAMES_H
#define NAMES_H



#include "external/common_items/ConvenientParser.h"
#include "src/Configuration.h"
#include <map>
#include <optional>
#include <random>
#include <set>
#include <string>
#include <vector>



namespace HoI4
{

class Names
{
  public:
	class Factory;

	Names(std::map<std::string, std::vector<std::string>>&& maleNames,
		 std::map<std::string, std::vector<std::string>>&& femaleNames,
		 std::map<std::string, std::vector<std::string>>&& surnames,
		 std::map<std::string, std::vector<std::string>>&& femaleSurnames,
		 std::map<std::string, std::vector<std::string>>&& callsigns,
		 std::map<std::string, std::vector<std::string>>&& carCompanyNames,
		 std::map<std::string, std::vector<std::string>>&& weaponCompanyNames,
		 std::map<std::string, std::vector<std::string>>&& aircraftCompanyNames,
		 std::map<std::string, std::vector<std::string>>&& navalCompanyNames,
		 std::map<std::string, std::vector<std::string>>&& industryCompanyNames,
		 std::map<std::string, std::vector<std::string>>&& electronicCompanyNames,
		 std::map<std::string, std::vector<std::string>>&& intelligenceAgencyNames):
		 maleNames(maleNames), femaleNames(femaleNames), surnames(surnames), femaleSurnames(femaleSurnames),
		 callsigns(callsigns), carCompanyNames(carCompanyNames), weaponCompanyNames(weaponCompanyNames),
		 aircraftCompanyNames(aircraftCompanyNames), navalCompanyNames(navalCompanyNames),
		 industryCompanyNames(industryCompanyNames), electronicCompanyNames(electronicCompanyNames),
		 intelligenceAgencyNames(intelligenceAgencyNames)
	{
	}

	[[nodiscard]] std::optional<std::vector<std::string>> getMaleNames(const std::string& culture) const;
	[[nodiscard]] std::optional<std::vector<std::string>> getFemaleNames(const std::string& culture) const;
	[[nodiscard]] std::optional<std::vector<std::string>> getSurnames(const std::string& culture) const;
	[[nodiscard]] std::optional<std::vector<std::string>> getFemaleSurnames(const std::string& culture) const;
	[[nodiscard]] std::optional<std::vector<std::string>> getCallsigns(const std::string& culture) const;

	[[nodiscard]] std::optional<std::string> getMaleName(const std::string& culture, std::mt19937& generator);
	[[nodiscard]] std::optional<std::string> getFemaleName(const std::string& culture, std::mt19937& generator);
	[[nodiscard]] std::optional<std::string> getSurname(const std::string& culture, std::mt19937& generator);
	[[nodiscard]] std::optional<std::string> getFemaleSurname(const std::string& culture, std::mt19937& generator);
	[[nodiscard]] std::optional<std::string> getCallsign(const std::string& culture, std::mt19937& generator);

	[[nodiscard]] std::optional<std::string> takeCarCompanyName(const std::string& culture, std::mt19937& generator);
	[[nodiscard]] std::optional<std::string> takeWeaponCompanyName(const std::string& culture, std::mt19937& generator);
	[[nodiscard]] std::optional<std::string> takeAircraftCompanyName(const std::string& culture,
		 std::mt19937& generator);
	[[nodiscard]] std::optional<std::string> takeNavalCompanyName(const std::string& culture, std::mt19937& generator);
	[[nodiscard]] std::optional<std::string> takeIndustryCompanyName(const std::string& culture,
		 std::mt19937& generator);
	[[nodiscard]] std::optional<std::string> takeElectronicCompanyName(const std::string& culture,
		 std::mt19937& generator);

	[[nodiscard]] std::optional<std::string> takeIntelligenceAgencyName(const std::string& culture,
		 std::mt19937& generator);

  private:
	std::optional<std::string> takeCompanyName(std::map<std::string, std::vector<std::string>>& companyNames,
		 const std::string& culture,
		 std::mt19937& generator);

	std::map<std::string, std::vector<std::string>> maleNames;
	std::map<std::string, std::vector<std::string>> femaleNames;
	std::map<std::string, std::vector<std::string>> surnames;
	std::map<std::string, std::vector<std::string>> femaleSurnames;
	std::map<std::string, std::vector<std::string>> callsigns;

	std::map<std::string, std::vector<std::string>> carCompanyNames;
	std::map<std::string, std::vector<std::string>> weaponCompanyNames;
	std::map<std::string, std::vector<std::string>> aircraftCompanyNames;
	std::map<std::string, std::vector<std::string>> navalCompanyNames;
	std::map<std::string, std::vector<std::string>> industryCompanyNames;
	std::map<std::string, std::vector<std::string>> electronicCompanyNames;

	std::map<std::string, std::vector<std::string>> intelligenceAgencyNames;

	// std::mt19937 generator;
};


class Names::Factory: commonItems::parser
{
  public:
	std::unique_ptr<Names> getNames(const Configuration& theConfiguration);

	// HoI4 never repeats a name and surname combination, so a handful of surnames quickly runs out. Cultures with too
	// few surnames also get the surnames of the other cultures in their culture group.
	static void supplementSurnames(std::map<std::string, std::vector<std::string>>& surnames,
		 const std::map<std::string, std::vector<std::string>>& cultureGroups,
		 size_t minimumSurnames);

  private:
	void processVic2CulturesFile(const std::filesystem::path& filename);
	void processNamesFile();
	void checkForNames();
	void addNamesToMap(std::map<std::string, std::vector<std::string>>& map,
		 const std::string& culture,
		 std::vector<std::string>&& newNames) const;

	std::map<std::string, std::vector<std::string>> maleNames;
	std::map<std::string, std::vector<std::string>> femaleNames;
	std::map<std::string, std::vector<std::string>> surnames;
	std::map<std::string, std::vector<std::string>> femaleSurnames;
	std::map<std::string, std::vector<std::string>> callsigns;

	std::map<std::string, std::vector<std::string>> carCompanyNames;
	std::map<std::string, std::vector<std::string>> weaponCompanyNames;
	std::map<std::string, std::vector<std::string>> aircraftCompanyNames;
	std::map<std::string, std::vector<std::string>> navalCompanyNames;
	std::map<std::string, std::vector<std::string>> industryCompanyNames;
	std::map<std::string, std::vector<std::string>> electronicCompanyNames;

	std::map<std::string, std::vector<std::string>> intelligenceAgencyNames;

	// the cultures in each culture group
	std::map<std::string, std::vector<std::string>> cultureGroups;
	std::set<std::string> groupedCultures;
};

} // namespace HoI4



#endif // NAMES_H