#include "GraveyardCommand.hpp"
#include "Game.hpp"

void GraveyardCommand::execute(const std::vector<std::string> &arguments)
{

  if (arguments.size() != 0)
  {
    game_->printMsg("E_INVALID_PARAM_COUNT");
    return;
  }

  Player& player = game_->currentPlayer();
  Deck& graveyard = player.getGraveyard();
  auto& graveyard_cards = graveyard.getCards();

  if (graveyard_cards.empty())
  {
    game_->printMsg("D_BORDER_GRAVEYARD");
    game_->printMsg("D_BORDER_D");
    return;
  }
  
  game_->printMsg("D_BORDER_GRAVEYARD");
  for (auto it = graveyard_cards.rbegin(); it != graveyard_cards.rend(); ++it)
  {
    const auto& card = *it;

    std::cout << card->getId()
              << " | " << card->getName()
              << '\n';
  }
  game_->printMsg("D_BORDER_D");  
}
