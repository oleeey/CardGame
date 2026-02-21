#include "CreatureCard.hpp"
#include "Utils.hpp"
#include <algorithm>

std::vector<std::string> CreatureCard::getCardLines() const
{
  std::vector<std::string> lines;

  std::string last_line;
  std::string traits_line;

  lines.push_back(" _____M" + Utils::intToTwoDigitString(mana_cost_));
  lines.push_back("| " + id_ + " |");

  traits_line = CreatureCard::getTraitsLine();

  lines.push_back("| " + traits_line + " |");

  last_line = "A" + Utils::intToTwoDigitString(curr_attack_);
  last_line += "___H" + Utils::intToTwoDigitString(curr_health_);

  lines.push_back(last_line);

  return lines;
}

bool CreatureCard::hasTrait(const std::string &has_trait) const
{
  if (has_trait.empty())
    return false;
  char initial = has_trait[0];
  for (const auto &trait : current_traits_)
  {
    if (!trait.empty() && trait[0] == initial)
    {
      return true;
    }
  }
  return false;
}

void CreatureCard::addTrait(const std::string &trait)
{
  if (std::find(current_traits_.begin(), current_traits_.end(), trait) == current_traits_.end())
  {
    current_traits_.push_back(trait);
  }
}

void CreatureCard::resetToBase()
{
  curr_health_ = health_;
  curr_attack_ = attack_;
  current_traits_ = traits_;
}

std::string CreatureCard::getTraitsLine() const
{
  std::string traits_line;
  std::vector<std::string> sorted_traits = current_traits_;

  std::sort(sorted_traits.begin(), sorted_traits.end());

  if (sorted_traits.size() < 5)
  {
    for (size_t i = 0; i < 5; i++)
    {

      if (i < sorted_traits.size() && sorted_traits.at(i)[0] != '-')
      {
        traits_line += sorted_traits.at(i)[0];
      }
      else
      {
        traits_line += ' ';
      }
    }
  }
  else
  {
    for (size_t i = 0; i < 4; i++)
    {
      traits_line += sorted_traits.at(i)[0];
    }
    traits_line += '+';
  }

  return traits_line;
}

std::string CreatureCard::getTraitsLineInfo() const
{
  if (traits_.empty())
  {
    return {};
  }

  std::vector<std::string> sorted_traits = traits_;
  std::sort(sorted_traits.begin(), sorted_traits.end());
  std::string traits_line;

  for (size_t i = 0; i < sorted_traits.size(); ++i)
  {
    traits_line += sorted_traits[i];
    if (i + 1 < sorted_traits.size())
      traits_line += ", ";
  }
  return traits_line;
}

bool CreatureCard::removeTrait(const std::string &trait_to_remove)
{
  if (trait_to_remove.empty())
  {
    return false;
  }

  char initial = trait_to_remove[0];

  for (auto it = current_traits_.begin(); it != current_traits_.end(); ++it)
  {
    if (!it->empty() && (*it)[0] == initial)
    {
      current_traits_.erase(it);
      return true;
    }
  }
  return false;
}
