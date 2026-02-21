#include "Slot.hpp"

Slot::Slot(int id) : id_{id} {};

bool Slot::isOccupied() const
{
  if (!card_)
  {
    return false;
  }

  return true;
}

bool Slot::placeCreature(std::shared_ptr<Card> card)
{
  if (isOccupied())
  {
    return false;
  }
  card_ = card;
  return true;
}

void Slot::removeCreature()
{
  card_ = nullptr;
}

std::shared_ptr<Card> Slot::getAndRemoveCreature()
{
  auto removedCard = card_;
  card_ = nullptr;
  return removedCard;
}

std::vector<std::string> Slot::getSlotStrings()
{
  const int LINE_NUMBERS = 4;
  std::vector<std::string> lines;
  if (isOccupied())
  {
    lines = card_->getCardLines();
  }
  else
  {
    for (int i = 0; i < LINE_NUMBERS; i++)
    {
      lines.push_back(std::string(9, ' '));
    }
  }

  return lines;
}
