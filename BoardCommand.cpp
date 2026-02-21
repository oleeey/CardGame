#include "BoardCommand.hpp"

void BoardCommand::execute(const std::vector<std::string> &arguments)
{
  if (arguments.size() != 0)
  {
    game_->printMsg("E_INVALID_PARAM_COUNT");
    return;
  }

  game_->toggleBoardPrint();
  if (game_->getBoardPrint())
  {
    game_->getBoard().printBoard(game_->defender(), game_->attacker());
  }
}
