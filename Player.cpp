#include "Player.hpp"
#include "PlayerId.hpp"

bool Player::drawCard()
{
  auto card = deck_.popTop();
  if (card == nullptr)
  {
    return false;
  }

  hand_.addCard(std::move(card));
  return true;
}

PlayerId Player::getPlayerId()
{
  if (id_ == 1)
  {
    return PlayerId::One;
  }
  else
  {
    return PlayerId::Two;
  }
}
