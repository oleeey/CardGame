#include "SpellCard.hpp"

std::vector<std::string> SpellCard::getCardLines() const
{
  std::vector<std::string> lines;

  std::string last_line;
  std::string traits_line;

  if (mana_cost_ == -1)
  {
    lines.push_back(" _____MXX");
  }
  else
  {
    lines.push_back(" _____M" + Utils::intToTwoDigitString(mana_cost_));
  }
  lines.push_back("| " + id_ + " |");
  lines.push_back("|       |");
  lines.push_back(" _______ ");

  return lines;
}

std::string SpellCard::getSpellTypeStr()
{
  if (spell_type_ == SpellType::General)
  {
    return "General";
  }
  if (spell_type_ == SpellType::Target)
  {
    return "Target";
  }
  if (spell_type_ == SpellType::Graveyard)
  {
    return "Graveyard";
  }
  return "Unknown";
}
