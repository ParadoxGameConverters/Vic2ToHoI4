#include "src/HOI4World/Decisions/NavalTreatyDecisions.h"
#include <map>
#include <regex>
#include <sstream>



namespace
{

bool updateAbandonTreatyDemocratic(HoI4::decision& decision,
	 const std::set<std::string>& majorIdeologies,
	 const std::vector<std::string>& /*strongestGpNavies*/)
{
	if (majorIdeologies.contains("democratic"))
	{
		return false;
	}

	std::string newVisible = "= {\n";
	newVisible += "\t\t\thas_naval_treaty_trigger = yes\n";
	newVisible += "\t\t\tOR = {\n";
	newVisible += "\t\t\t\thas_government = neutrality\n";
	newVisible += "\t\t\t}\n";
	newVisible += "\t\t}";
	decision.setVisible(newVisible);

	return true;
}


bool updateCheatOnTreatyDemocratic(HoI4::decision& decision,
	 const std::set<std::string>& majorIdeologies,
	 const std::vector<std::string>& /*strongestGpNavies*/)
{
	if (majorIdeologies.contains("democratic"))
	{
		return false;
	}

	decision.setVisible(
		 std::regex_replace(decision.getVisible(), std::regex("[ \\t]*has_government = democratic\\s*?\\n"), ""));

	return true;
}


bool updateExposeFromTreatyViolation(HoI4::decision& decision,
	 const std::set<std::string>& majorIdeologies,
	 const std::vector<std::string>& /*strongestGpNavies*/)
{
	if (majorIdeologies.contains("democratic"))
	{
		return false;
	}

	decision.setCompleteEffect(
		 std::regex_replace(decision.getCompleteEffect(), std::regex("[ \\t]*has_government = democratic\\s*?\\n"), ""));

	return true;
}


bool updateAbandonTreatyFascist(HoI4::decision& decision,
	 const std::set<std::string>& majorIdeologies,
	 const std::vector<std::string>& /*strongestGpNavies*/)
{
	std::string newAiWillDo = "= {\n\t\t\tfactor = 1\n\t\t}";
	decision.setAiWillDo(newAiWillDo);

	std::string newVisible = "= {\n";
	newVisible += "\t\t\thas_naval_treaty_trigger = yes\n";
	newVisible += "\t\t\tOR = { \n";
	for (const auto& ideology: majorIdeologies)
	{
		if ((ideology == "democratic") || (ideology == "neutrality"))
		{
			continue;
		}
		newVisible += "\t\t\t\thas_government = " + ideology + "\n";
	}
	newVisible += "\t\t\t}\n";
	newVisible += "\t\t}";
	decision.setVisible(newVisible);

	return true;
}


bool updateCheatOnTreaty(HoI4::decision& decision,
	 const std::set<std::string>& majorIdeologies,
	 const std::vector<std::string>& /*strongestGpNavies*/)
{
	std::string newAiWillDo = "= {\n\t\t\tfactor = 3\n\t\t}";
	decision.setAiWillDo(newAiWillDo);

	std::string newVisible = "= {\n";
	newVisible += "\t\t\tOR = {\n";
	newVisible += "\t\t\t\thas_idea = MTG_naval_treaty_adherent\n";
	newVisible += "\t\t\t\thas_idea = MTG_naval_treaty_adherent_reduced\n";
	newVisible += "\t\t\t}\n";
	newVisible += "\t\t\tOR = {\n";
	for (const auto& ideology: majorIdeologies)
	{
		if ((ideology == "democratic") || (ideology == "neutrality"))
		{
			continue;
		}
		newVisible += "\t\t\t\thas_government = " + ideology + "\n";
	}
	newVisible += "\t\t\t}\n";
	newVisible += "\t\t}";
	decision.setVisible(newVisible);

	return true;
}


bool updateInviteFromToTreaty(HoI4::decision& decision,
	 const std::set<std::string>& majorIdeologies,
	 const std::vector<std::string>& strongestGpNavies)
{
	std::stringstream newTargetTrigger;
	newTargetTrigger << "= {\n";
	newTargetTrigger << "\t\t\tFROM = { \n";
	newTargetTrigger << "\t\t\t\thas_war = no\n";
	newTargetTrigger << "\t\t\t\thas_naval_treaty_trigger = no\n";
	newTargetTrigger << "\t\t\t\tNOT = { has_country_flag = MTG_naval_treaty_abandoned }\n";
	newTargetTrigger << "\t\t\t\tNOT = { has_country_flag = MTG_refused_naval_treaty }\n";
	newTargetTrigger << "\t\t\t\tif = {\n";
	newTargetTrigger << "\t\t\t\t\tlimit = { " << *strongestGpNavies.begin()
						  << " = { has_naval_treaty_trigger = yes } }\n";
	newTargetTrigger << "\t\t\t\t\tnaval_strength_comparison = {\n";
	newTargetTrigger << "\t\t\t\t\t\tother = " << *strongestGpNavies.begin() << "\n";
	newTargetTrigger << "\t\t\t\t\t\tratio > 0.35\n";
	newTargetTrigger << "\t\t\t\t\t\tsub_unit_def_weights = {\n";
	newTargetTrigger << "\t\t\t\t\t\t\tcarrier = 0.25\n";
	newTargetTrigger << "\t\t\t\t\t\t\tbattleship = 1\n";
	newTargetTrigger << "\t\t\t\t\t\t\tbattle_cruiser = 0.8\n";
	newTargetTrigger << "\t\t\t\t\t\t\theavy_cruiser = 0.5\n";
	newTargetTrigger << "\t\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t}\n";
	for (int i = 1; i < strongestGpNavies.size(); i++)
	{
		newTargetTrigger << "\t\t\t\telse_if = {\n";
		newTargetTrigger << "\t\t\t\t\tlimit = { " << strongestGpNavies[i] << " = { has_naval_treaty_trigger = yes } }\n";
		newTargetTrigger << "\t\t\t\t\tnaval_strength_comparison = {\n";
		newTargetTrigger << "\t\t\t\t\t\tother = " << strongestGpNavies[i] << "\n";
		newTargetTrigger << "\t\t\t\t\t\tratio > 0.35\n";
		newTargetTrigger << "\t\t\t\t\t\tsub_unit_def_weights = {\n";
		newTargetTrigger << "\t\t\t\t\t\t\tcarrier = 0.25\n";
		newTargetTrigger << "\t\t\t\t\t\t\tbattleship = 1\n";
		newTargetTrigger << "\t\t\t\t\t\t\tbattle_cruiser = 0.8\n";
		newTargetTrigger << "\t\t\t\t\t\t\theavy_cruiser = 0.5\n";
		newTargetTrigger << "\t\t\t\t\t\t}\n";
		newTargetTrigger << "\t\t\t\t\t}\n";
		newTargetTrigger << "\t\t\t\t}\n";
	}
	newTargetTrigger << "\t\t\t\telse = {\n";
	newTargetTrigger << "\t\t\t\t\thas_navy_size = {\n";
	newTargetTrigger << "\t\t\t\t\t\ttype = capital_ship\n";
	newTargetTrigger << "\t\t\t\t\t\tsize > 15\n";
	newTargetTrigger << "\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t}\n";
	newTargetTrigger << "\t\t}";
	decision.setTargetTrigger(newTargetTrigger.str());

	std::string newAiWillDo = "= {\n";
	newAiWillDo += "\t\t\tfactor = 0\n";
	newAiWillDo += "\t\t\tmodifier = {\n";
	newAiWillDo += "\t\t\t\tOR = {\n";
	for (const auto& tag: strongestGpNavies)
	{
		newAiWillDo += "\t\t\t\t\tTAG = " + tag + "\n";
	}
	newAiWillDo += "\t\t\t\t}\n";
	newAiWillDo += "\t\t\t\tOR = {\n";
	if (majorIdeologies.contains("democratic"))
	{
		newAiWillDo += "\t\t\t\t\thas_government = democratic\n";
	}
	newAiWillDo += "\t\t\t\t\thas_government = neutrality\n";
	newAiWillDo += "\t\t\t\t}\n";
	newAiWillDo += "\t\t\t\tadd = 10\n";
	newAiWillDo += "\t\t\t}\n";
	newAiWillDo += "\t\t}";
	decision.setAiWillDo(newAiWillDo);

	return true;
}


bool updateSendTreatyWarningToFromPreviousSignatory(HoI4::decision& decision,
	 const std::set<std::string>& /*majorIdeologies*/,
	 const std::vector<std::string>& strongestGpNavies)
{
	std::stringstream newTargetTrigger;
	newTargetTrigger << "= {\n";
	newTargetTrigger << "\t\t\tFROM = { \n";
	newTargetTrigger << "\t\t\t\thas_war = no\n";
	newTargetTrigger << "\t\t\t\thas_country_flag = MTG_naval_treaty_abandoned\n";
	newTargetTrigger << "\t\t\t\tif = {\n";
	newTargetTrigger << "\t\t\t\t\tlimit = { " << *strongestGpNavies.begin()
						  << " = { has_naval_treaty_trigger = yes } }\n";
	newTargetTrigger << "\t\t\t\t\tnaval_strength_comparison = {\n";
	newTargetTrigger << "\t\t\t\t\t\tother = " << *strongestGpNavies.begin() << "\n";
	newTargetTrigger << "\t\t\t\t\t\tratio > 0.8\n";
	newTargetTrigger << "\t\t\t\t\t\tsub_unit_def_weights = {\n";
	newTargetTrigger << "\t\t\t\t\t\t\tcarrier = 0.25\n";
	newTargetTrigger << "\t\t\t\t\t\t\tbattleship = 1\n";
	newTargetTrigger << "\t\t\t\t\t\t\tbattle_cruiser = 0.8\n";
	newTargetTrigger << "\t\t\t\t\t\t\theavy_cruiser = 0.5\n";
	newTargetTrigger << "\t\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t}\n";
	for (int i = 1; i < strongestGpNavies.size(); i++)
	{
		newTargetTrigger << "\t\t\t\telse_if = {\n";
		newTargetTrigger << "\t\t\t\t\tlimit = { " << strongestGpNavies[i] << " = { has_naval_treaty_trigger = yes } }\n";
		newTargetTrigger << "\t\t\t\t\tnaval_strength_comparison = {\n";
		newTargetTrigger << "\t\t\t\t\t\tother = " << strongestGpNavies[i] << "\n";
		newTargetTrigger << "\t\t\t\t\t\tratio > 0.8\n";
		newTargetTrigger << "\t\t\t\t\t\tsub_unit_def_weights = {\n";
		newTargetTrigger << "\t\t\t\t\t\t\tcarrier = 0.25\n";
		newTargetTrigger << "\t\t\t\t\t\t\tbattleship = 1\n";
		newTargetTrigger << "\t\t\t\t\t\t\tbattle_cruiser = 0.8\n";
		newTargetTrigger << "\t\t\t\t\t\t\theavy_cruiser = 0.5\n";
		newTargetTrigger << "\t\t\t\t\t\t}\n";
		newTargetTrigger << "\t\t\t\t\t}\n";
		newTargetTrigger << "\t\t\t\t}\n";
	}
	newTargetTrigger << "\t\t\t\telse = {\n";
	newTargetTrigger << "\t\t\t\t\thas_navy_size = {\n";
	newTargetTrigger << "\t\t\t\t\t\ttype = capital_ship\n";
	newTargetTrigger << "\t\t\t\t\t\tsize > 20\n";
	newTargetTrigger << "\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t}\n";
	newTargetTrigger << "\t\t}";
	decision.setTargetTrigger(newTargetTrigger.str());

	std::string newAiWillDo = "= {\n";
	newAiWillDo += "\t\t\tfactor = 10\n";
	newAiWillDo += "\t\t\tmodifier = {\n";
	newAiWillDo += "\t\t\t\tNOT = {\n";
	newAiWillDo += "\t\t\t\t\tOR = {\n";
	for (const auto& tag: strongestGpNavies)
	{
		newAiWillDo += "\t\t\t\t\tTAG = " + tag + "\n";
	}
	newAiWillDo += "\t\t\t\t\t}\n";
	newAiWillDo += "\t\t\t\t}\n";
	newAiWillDo += "\t\t\t\tfactor = 0\n";
	newAiWillDo += "\t\t\t}\n";
	newAiWillDo += "\t\t}";
	decision.setAiWillDo(newAiWillDo);

	return true;
}


bool updateSendTreatyWarningToFrom(HoI4::decision& decision,
	 const std::set<std::string>& /*majorIdeologies*/,
	 const std::vector<std::string>& strongestGpNavies)
{
	std::stringstream newTargetTrigger;
	newTargetTrigger << "= {\n";
	newTargetTrigger << "\t\t\tFROM = {\n";
	newTargetTrigger << "\t\t\t\tOR = {\n";
	newTargetTrigger << "\t\t\t\t\tAND = {\n";
	newTargetTrigger << "\t\t\t\t\t\thas_war = no\n";
	newTargetTrigger << "\t\t\t\t\t\tnot = { has_country_flag = MTG_naval_treaty_abandoned }\n";
	newTargetTrigger << "\t\t\t\t\t\tNOT = { has_country_flag = MTG_refused_naval_treaty }\n";
	newTargetTrigger << "\t\t\t\t\t\thas_naval_treaty_trigger = no\n";
	newTargetTrigger << "\t\t\t\t\t\tif = {\n";
	newTargetTrigger << "\t\t\t\t\t\t\tlimit = { " << *strongestGpNavies.begin()
						  << " = { has_naval_treaty_trigger = yes } }\n";
	newTargetTrigger << "\t\t\t\t\t\t\tnaval_strength_comparison = {\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\tother = " << *strongestGpNavies.begin() << "\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\tratio > 1\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\tsub_unit_def_weights = {\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\t\tcarrier = 0.5\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\t\tbattleship = 1\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\t\tbattle_cruiser = 0.8\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\t\theavy_cruiser = 0.5\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t\t\t}\n";
	for (int i = 1; i < strongestGpNavies.size(); i++)
	{
		newTargetTrigger << "\t\t\t\t\t\telse_if = {\n";
		newTargetTrigger << "\t\t\t\t\t\t\tlimit = { " << strongestGpNavies[i]
							  << " = { has_naval_treaty_trigger = yes } }\n";
		newTargetTrigger << "\t\t\t\t\t\t\tnaval_strength_comparison = {\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\tother = " << strongestGpNavies[i] << "\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\tratio > 1\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\tsub_unit_def_weights = {\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\t\tcarrier = 0.5\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\t\tbattleship = 1\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\t\tbattle_cruiser = 0.8\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\t\theavy_cruiser = 0.5\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\t}\n";
		newTargetTrigger << "\t\t\t\t\t\t\t}\n";
		newTargetTrigger << "\t\t\t\t\t\t}\n";
	}
	newTargetTrigger << "\t\t\t\t\t\telse = { \n";
	newTargetTrigger << "\t\t\t\t\t\t\thas_navy_size = {\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\ttype = capital_ship\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\tsize > 50\n";
	newTargetTrigger << "\t\t\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t\tAND = {\n";
	newTargetTrigger << "\t\t\t\t\t\thas_naval_treaty_trigger = yes\n";
	newTargetTrigger << "\t\t\t\t\t\tif = {\n";
	newTargetTrigger << "\t\t\t\t\t\t\tlimit = { " << *strongestGpNavies.begin()
						  << " = { has_naval_treaty_trigger = yes } }\n";
	newTargetTrigger << "\t\t\t\t\t\t\tnaval_strength_comparison = {\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\tother = " << *strongestGpNavies.begin() << "\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\tratio > 1.1\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\tsub_unit_def_weights = {\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\t\tcarrier = 0.5\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\t\tbattleship = 1\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\t\tbattle_cruiser = 0.8\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\t\theavy_cruiser = 0.5\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t\t\t}\n";
	for (int i = 1; i < strongestGpNavies.size(); i++)
	{
		newTargetTrigger << "\t\t\t\t\t\telse_if = {\n";
		newTargetTrigger << "\t\t\t\t\t\t\tlimit = { " << strongestGpNavies[i]
							  << " = { has_naval_treaty_trigger = yes } }\n";
		newTargetTrigger << "\t\t\t\t\t\t\tnaval_strength_comparison = {\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\tother = " << strongestGpNavies[i] << "\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\tratio > 1.1\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\tsub_unit_def_weights = {\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\t\tcarrier = 0.5\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\t\tbattleship = 1\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\t\tbattle_cruiser = 0.8\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\t\theavy_cruiser = 0.5\n";
		newTargetTrigger << "\t\t\t\t\t\t\t\t}\n";
		newTargetTrigger << "\t\t\t\t\t\t\t}\n";
		newTargetTrigger << "\t\t\t\t\t\t}\n";
	}
	newTargetTrigger << "\t\t\t\t\t\telse = {\n";
	newTargetTrigger << "\t\t\t\t\t\t\thas_navy_size = {\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\ttype = capital_ship\n";
	newTargetTrigger << "\t\t\t\t\t\t\t\tsize > 50\n";
	newTargetTrigger << "\t\t\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t\t}\n";
	newTargetTrigger << "\t\t\t}\n";
	newTargetTrigger << "\t\t}";
	decision.setTargetTrigger(newTargetTrigger.str());

	std::string newAiWillDo = "= {\n";
	newAiWillDo += "\t\t\tfactor = 10\n";
	newAiWillDo += "\t\t\tmodifier = {\n";
	newAiWillDo += "\t\t\t\tNOT = {\n";
	newAiWillDo += "\t\t\t\t\tOR = {\n";
	for (const auto& tag: strongestGpNavies)
	{
		newAiWillDo += "\t\t\t\t\tTAG = " + tag + "\n";
	}
	newAiWillDo += "\t\t\t\t\t}\n";
	newAiWillDo += "\t\t\t\t}\n";
	newAiWillDo += "\t\t\t\tfactor = 0\n";
	newAiWillDo += "\t\t\t}\n";
	newAiWillDo += "\t\t}";
	decision.setAiWillDo(newAiWillDo);

	return true;
}


bool updateTreatyReductionMission(HoI4::decision& decision,
	 const std::set<std::string>& /*majorIdeologies*/,
	 const std::vector<std::string>& strongestGpNavies)
{
	std::string newAvailable = "= {\n";
	newAvailable += "\t\t\tif = {\n";
	newAvailable += "\t\t\t\tlimit = { " + *strongestGpNavies.begin() + " = { has_naval_treaty_trigger = yes } }\n";
	newAvailable += "\t\t\t\tnaval_strength_comparison = {\n";
	newAvailable += "\t\t\t\t\tother = " + *strongestGpNavies.begin() + "\n";
	newAvailable += "\t\t\t\t\tratio < 0.8\n";
	newAvailable += "\t\t\t\t\tsub_unit_def_weights = {\n";
	newAvailable += "\t\t\t\t\t\tcarrier = 0.25\n";
	newAvailable += "\t\t\t\t\t\tbattleship = 1\n";
	newAvailable += "\t\t\t\t\t\tbattle_cruiser = 0.8\n";
	newAvailable += "\t\t\t\t\t\theavy_cruiser = 0.5\n";
	newAvailable += "\t\t\t\t\t}\n";
	newAvailable += "\t\t\t\t}\n";
	newAvailable += "\t\t\t}\n";
	for (int i = 1; i < strongestGpNavies.size(); i++)
	{
		newAvailable += "\t\t\telse_if = {\n";
		newAvailable += "\t\t\t\tlimit = { " + strongestGpNavies[i] + " = { has_naval_treaty_trigger = yes } }\n";
		newAvailable += "\t\t\t\tnaval_strength_comparison = {\n";
		newAvailable += "\t\t\t\t\tother = " + strongestGpNavies[i] + "\n";
		newAvailable += "\t\t\t\t\tratio < 0.8\n";
		newAvailable += "\t\t\t\t\tsub_unit_def_weights = {\n";
		newAvailable += "\t\t\t\t\t\tcarrier = 0.25\n";
		newAvailable += "\t\t\t\t\t\tbattleship = 1\n";
		newAvailable += "\t\t\t\t\t\tbattle_cruiser = 0.8\n";
		newAvailable += "\t\t\t\t\t\theavy_cruiser = 0.5\n";
		newAvailable += "\t\t\t\t\t}\n";
		newAvailable += "\t\t\t\t}\n";
		newAvailable += "\t\t\t}\n";
	}
	newAvailable += "\t\t\telse = {\n";
	newAvailable += "\t\t\t\thas_navy_size = {\n";
	newAvailable += "\t\t\t\t\ttype = capital_ship\n";
	newAvailable += "\t\t\t\t\tsize < 20\n";
	newAvailable += "\t\t\t\t}\n";
	newAvailable += "\t\t\t}\n";
	newAvailable += "\t\t}";
	decision.setAvailable(newAvailable);

	return true;
}


bool updateTreatyReductionSignatoryMission(HoI4::decision& decision,
	 const std::set<std::string>& /*majorIdeologies*/,
	 const std::vector<std::string>& strongestGpNavies)
{
	std::string newAvailable = "= {\n";
	newAvailable += "\t\t\tif = {\n";
	newAvailable += "\t\t\t\tlimit = { " + *strongestGpNavies.begin() + " = { has_naval_treaty_trigger = yes } }\n";
	newAvailable += "\t\t\t\tnaval_strength_comparison = {\n";
	newAvailable += "\t\t\t\t\tother = " + *strongestGpNavies.begin() + "\n";
	newAvailable += "\t\t\t\t\tratio < 1\n";
	newAvailable += "\t\t\t\t\tsub_unit_def_weights = {\n";
	newAvailable += "\t\t\t\t\t\tcarrier = 0.5\n";
	newAvailable += "\t\t\t\t\t\tbattleship = 1\n";
	newAvailable += "\t\t\t\t\t\tbattle_cruiser = 0.8\n";
	newAvailable += "\t\t\t\t\t\theavy_cruiser = 0.5\n";
	newAvailable += "\t\t\t\t\t}\n";
	newAvailable += "\t\t\t\t}\n";
	newAvailable += "\t\t\t}\n";
	for (int i = 1; i < strongestGpNavies.size(); i++)
	{
		newAvailable += "\t\t\telse_if = {\n";
		newAvailable += "\t\t\t\tlimit = { " + strongestGpNavies[i] + " = { has_naval_treaty_trigger = yes } }\n";
		newAvailable += "\t\t\t\tnaval_strength_comparison = {\n";
		newAvailable += "\t\t\t\t\tother = " + strongestGpNavies[i] + "\n";
		newAvailable += "\t\t\t\t\tratio < 1\n";
		newAvailable += "\t\t\t\t\tsub_unit_def_weights = {\n";
		newAvailable += "\t\t\t\t\t\tcarrier = 0.5\n";
		newAvailable += "\t\t\t\t\t\tbattleship = 1\n";
		newAvailable += "\t\t\t\t\t\tbattle_cruiser = 0.8\n";
		newAvailable += "\t\t\t\t\t\theavy_cruiser = 0.5\n";
		newAvailable += "\t\t\t\t\t}\n";
		newAvailable += "\t\t\t\t}\n";
		newAvailable += "\t\t\t}\n";
	}
	newAvailable += "\t\t\telse = {\n";
	newAvailable += "\t\t\t\thas_navy_size = {\n";
	newAvailable += "\t\t\t\t\ttype = capital_ship\n";
	newAvailable += "\t\t\t\t\tsize < 50\n";
	newAvailable += "\t\t\t\t}\n";
	newAvailable += "\t\t\t}\n";
	newAvailable += "\t\t}";
	decision.setAvailable(newAvailable);

	return true;
}


using DecisionUpdater = bool (*)(HoI4::decision&, const std::set<std::string>&, const std::vector<std::string>&);

// the functions that update the decisions, by the names of the decisions. They return whether they changed anything.
const std::map<std::string, DecisionUpdater> decisionUpdaters = {
	 {"MTG_abandon_treaty_democratic", updateAbandonTreatyDemocratic},
	 {"MTG_cheat_on_treaty_democratic", updateCheatOnTreatyDemocratic},
	 {"MTG_expose_FROM_treaty_violation", updateExposeFromTreatyViolation},
	 {"MTG_abandon_treaty_fascist", updateAbandonTreatyFascist},
	 {"MTG_cheat_on_treaty", updateCheatOnTreaty},
	 {"MTG_invite_FROM_to_treaty", updateInviteFromToTreaty},
	 {"MTG_send_treaty_warning_to_FROM_previous_signatory", updateSendTreatyWarningToFromPreviousSignatory},
	 {"MTG_send_treaty_warning_to_FROM", updateSendTreatyWarningToFrom},
	 {"MTG_treaty_reduction_mission", updateTreatyReductionMission},
	 {"MTG_treaty_reduction_signatory_mission", updateTreatyReductionSignatoryMission},
};

} // namespace



void HoI4::NavalTreatyDecisions::updateDecisions(const std::set<std::string>& majorIdeologies,
	 const std::vector<std::string>& strongestGpNavies)
{
	if (strongestGpNavies.empty())
	{
		decisions.clear();
		return;
	}

	for (auto& decisionsCategory: decisions)
	{
		for (auto decision: decisionsCategory.getDecisions())
		{
			const auto updater = decisionUpdaters.find(decision.getName());
			if (updater == decisionUpdaters.end())
			{
				continue;
			}

			if (updater->second(decision, majorIdeologies, strongestGpNavies))
			{
				decisionsCategory.replaceDecision(decision);
			}
		}
	}
}