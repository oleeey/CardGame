#include "InfoCommand.hpp"

void InfoCommand::execute(const std::vector<std::string> &arguments)
{
  if (arguments.size() != 1)
  {
    game_->printMsg("E_INVALID_PARAM_COUNT");
    return;
  }

  std::shared_ptr<Card> card;
  try
  {
    card = game_->cardsConfig().getCard(Utils::stringToUpper(arguments[0]));
  }
  catch (const std::runtime_error &)
  {
    game_->printMsg("E_INVALID_CARD");
    return;
  }

  game_->printMsg("D_BORDER_INFO");
  std::cout << card->getName() << " [" << card->getId() << "] (";

  if (card->getManaCost() == -1)
  {
    std::cout << "XX";
  }
  else
  {
    std::cout << card->getManaCost();
  }
  std::cout << " mana)\nType: " << card->getTypeStr() << "\n";

  if (card->getType() == CardType::Creature)
  {
    auto creatureCard = dynamic_cast<CreatureCard *>(card.get());
    if (creatureCard)
    {
      std::cout << "Base Attack: " << creatureCard->getBaseAttack() << "\nBase Health: " << creatureCard->getBaseHealth() << "\nBase Traits: ";
      if (creatureCard->getTraits().empty())
      {
        std::cout << "-\n";
      }
      else
      {
        std::cout << creatureCard->getTraitsLineInfo() << "\n";
      }
    }
  }
  else
  {
    auto spellCard = dynamic_cast<SpellCard *>(card.get());
    if (spellCard)
    {
      std::cout << "Effect: " << spellCard->getEffect() << "\n";
    }
  }
  game_->printMsg("D_BORDER_D");
}
