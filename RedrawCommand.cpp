#include "RedrawCommand.hpp"
#include "Game.hpp"

void RedrawCommand::execute(const std::vector<std::string> &args)
{
  auto &player = game_->currentPlayer();
  auto &hand = player.getHand();
  auto &deck = player.getDeck();

  if (!args.empty())
  {
    game_->printMsg("E_INVALID_PARAM_COUNT");
    return;
  }

  if (!player.getCanRedraw())
  {
    game_->printMsg("E_REDRAW_DISABLED");
    return;
  }

  if (hand.size() < 2)
  {
    game_->printMsg("E_REDRAW_NOT_ENOUGH_CARDS");
    return;
  }

  const int oldHandSize = static_cast<int>(hand.size());

  while (!hand.getCards().empty())
  {
    deck.addCard(hand.popTop());
  }

  const int cardsToDraw = oldHandSize - 1;
  for (int i = 0; i < cardsToDraw; ++i)
  {
    if (!player.drawCard())
      break;
  }

  player.increaseNumRedraw();
}
