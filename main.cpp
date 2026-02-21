//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - main.cpp
//
// Magical OOPerations is a two-player strategy card game.
// Each player has health points and mana to play creatures and spells.
// The goal is to reduce the opponent’s health to zero or win if they can no longer draw cards.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#include "Game.hpp"
#include "Board.hpp"
#include "PlayerId.hpp"
#include "HelpConfig.hpp"
#include "HelpCommand.hpp"
//---------------------------------------------------------------------------------------------------------------------
///
/// Entry point of the program. Initializes the game and executes
/// the main game loop, which includes setup, battle, and end phases.
///
/// @param argc Number of command-line arguments
/// @param argv Command-line arguments (expects 2: path to player files)
///
/// @return Exit code (0 = success, 2 = invalid args, 3 = invalid game setup)
//
int main(int argc, char *argv[])
{
  if (argc != 3)
  {
    std::cout << "[ERROR] Wrong number of parameters.\n";
    return 2;
  }

  Game game(argv[1], argv[2], "data/all_cards.txt", "data/traits.txt", "data/help.txt");
  if (!game.isValid())
  {
    return 3;
  }
  game.start();

  HelpConfig help_config("data/help.txt");
  HelpCommand help_command(help_config, &game);

  while (!game.isGameOver() && game.getCurrRound() < game.getMaxRounds())
  {
    game.increaseCurrRound();

    game.beginRound(game.getCurrRound());
    if (game.isGameOver())
    {
      break;
    }

    game.setupPhase();
    if (game.isGameOver())
    {
      break;
    }

    game.battlePhase();
    if (game.isGameOver())
    {
      break;
    }

    game.roundEnd(game.getCurrRound());
    if (game.isGameOver())
    {
      break;
    }
  }

  if (!game.isQuit())
  {
    game.finalPhase();
  }

  return 0;
}
