#include "CardsConfig.hpp"

std::shared_ptr<Card> CardsConfig::getCard(const std::string &id) const
{
  auto it = cards_.find(id);

  if (it == cards_.end())
  {
    throw std::runtime_error("Card not found: " + id);
  }
  return it->second->clone();
}

void CardsConfig::setConfig(std::vector<std::string> new_config)
{
  config_ = new_config;
  initCardsConfig();
}

void CardsConfig::initCardsConfig()
{
  CardType type = CardType::Spell;
  std::string spell_category;

  for (int index = 1; index < (int)config_.size(); ++index)
  {
    const std::string &line = config_[index];

    if (line == "CREATURE")
    {
      type = CardType::Creature;
      continue;
    }
    else if (line == "SPELL" ||
             line == "SPELLS_GENERAL" ||
             line == "SPELLS_TARGET" ||
             line == "SPELLS_GRAVEYARD")
    {
      type = CardType::Spell;
      spell_category = line;
      continue;
    }

    auto parts = Utils::separateString(line, ';');

    try
    {
      const std::string &mana = parts[0];
      const std::string &id = parts[1];
      const std::string &name = parts[2];

      if (type == CardType::Creature)
      {
        if (parts.size() < 6)
        {
          throw std::runtime_error("Ungültige CREATURE-Zeile: " + line);
        }

        std::vector<std::string> traits;

        if (parts[3] != "-")
        {
          traits = Utils::separateString(parts[3], ',');
        }

        int attack = std::stoi(parts[4]);
        int health = std::stoi(parts[5]);

        cards_.emplace(id, std::make_shared<CreatureCard>(id, name, mana, attack, health, traits));
      }
      else
      {
        if (parts.size() < 4)
        {
          throw std::runtime_error("Ungültige SPELL-Zeile: " + line);
        }

        const std::string &effect = parts[3];
        cards_.emplace(id, std::make_shared<SpellCard>(id, name, mana, effect, spell_category));
      }
    }
    catch (const std::exception &e)
    {
      std::cerr << "Fehler beim Parsen: " << e.what() << " (\"" << line << "\")\n";
    }
  }
}

bool CardsConfig::exists(const std::string &id) const
{
  std::string upper_id = Utils::stringToUpper(id);
  return cards_.contains(upper_id);
}
