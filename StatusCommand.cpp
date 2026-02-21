#include "StatusCommand.hpp"
#include "Game.hpp"

void StatusCommand::execute(const std::vector<std::string> &arguments)
{
  if (arguments.size() != 0)
  {
    game_->printMsg("E_INVALID_PARAM_COUNT");
    return;
  }
  const Player &p1 = game_->player1();
  const Player &p2 = game_->player2();
  const bool p1IsAttacker = (&game_->attacker() == &p1);

  game_->printMsg("D_BORDER_STATUS");

  std::cout << "Player 1\n"
            << "Role: " << (p1IsAttacker ? "Attacker" : "Defender") << '\n'
            << "Health: " << p1.getCurrentHealth() << '\n'
            << "Mana: " << p1.getCurrentMana() << " / "
            << p1.manaPoolSize() << '\n'
            << "Remaining Deck: " << p1.getDeck().size() << " card(s)\n"
            << "Graveyard Size: " << p1.getGraveyard().size() << " card(s)\n";

  game_->printMsg("D_BORDER_C");

  std::cout << "Player 2\n"
            << "Role: " << (p1IsAttacker ? "Defender" : "Attacker") << '\n'
            << "Health: " << p2.getCurrentHealth() << '\n'
            << "Mana: " << p2.getCurrentMana() << " / "
            << p2.manaPoolSize() << '\n'
            << "Remaining Deck: " << p2.getDeck().size() << " card(s)\n"
            << "Graveyard Size: " << p2.getGraveyard().size() << " card(s)\n";

  game_->printMsg("D_BORDER_D");
}

