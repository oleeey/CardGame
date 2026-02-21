//---------------------------------------------------------------------------------------------------------------------
//
// Card Game - Game.hpp
//
// Defines the Game class, which manages the core mechanics of Magical OOPerations.
// This includes game initialization, round and phase control, player interaction,
// card handling, and victory condition management.
//
// Group: Herbsthofer Julia
//
// Author: Leon, Johannes, Oliver
//---------------------------------------------------------------------------------------------------------------------
//
#ifndef GAME_HPP
#define GAME_HPP

#include "Player.hpp"
#include "ConfigParser.hpp"
#include "GameConfig.hpp"
#include "MessageConfig.hpp"
#include "CardsConfig.hpp"
#include "TraitsConfig.hpp"
#include "HelpConfig.hpp"
#include "Board.hpp"
#include "CommandParser.hpp"
#include "Command.hpp"

//---------------------------------------------------------------------------------------------------------------------
///
/// Defines how a game can end.
///
/// - DEFAULT: No end condition met yet.
/// - END_PLAYER_DEFEATED: A player's health dropped to 0.
/// - END_DRAW_CARD: A player couldn't draw a card.
/// - END_MAX_ROUNDS: The maximum number of rounds has been reached.
///
enum class EndType
{
  DEFAULT,
  END_PLAYER_DEFEATED,
  END_DRAW_CARD,
  END_MAX_ROUNDS
};

//---------------------------------------------------------------------------------------------------------------------
///
/// Represents the main game controller. Handles player setup, game state,
/// all gameplay phases, turn management, and game-ending conditions.
///
class Game
{
private:
  Player player1_;
  Player player2_;
  Player *attacker_;
  Player *defender_;
  Player *current_player_;
  Player *winner_;
  EndType end_type_;
  ConfigParser config_parser_;
  std::string game_config_path_;
  std::string msg_config_path_;
  GameConfig game_config_;
  MessageConfig msg_config_;
  CardsConfig cards_config_;
  TraitsConfig traits_config_;
  HelpConfig help_config_;
  Board board_;
  bool game_over_;
  bool board_print_;
  bool is_quit_;
  std::vector<std::string> input_;
  int curr_round_;

public:
  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Constructs the Game object, initializes configurations and players.
  ///
  /// @param game_config_path Path to the game configuration file
  /// @param msg_config_path Path to the message configuration file
  /// @param cards_config_path Path to the cards configuration file
  /// @param traits_config_path Path to the traits configuration file
  /// @param help_config_path Path to the help configuration file
  //
  Game(std::string game_config_path, std::string msg_config_path, std::string cards_config_path,
       std::string traits_config_path, std::string help_config_path);

  //------------------------------------------------------------------------------------------------------------------
  /// Copy constructor is deleted to prevent copying of Game objects.
  ///
  //
  Game(const Game &other) = delete;

  ///---------------------------------------------------------------------------------------------------------------
  /// Deleted copy assignment operator.
  ///
  /// @param other The Game object to copy from.
  ///
  Game &operator=(const Game &other) = delete;

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Default destructor for the Game class.
  //
  ~Game() = default;

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Initializes the players, sets health and mana, and loads their decks.
  //
  void initPlayers();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Adds the cards from a given deck to a player's deck zone.
  ///
  /// @param player The player to receive the cards
  /// @param deck The list of card IDs to add
  //
  void addPlayerCards(Player &player, std::vector<std::string> deck);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Prints a message by key from the message configuration file.
  ///
  /// @param key The message key
  //
  void printMsg(const std::string &key);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns true if the game is over.
  ///
  /// @return true if game is over
  //
  bool isGameOver();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Gets the maximum number of rounds from the game configuration.
  ///
  /// @return The maximum number of rounds
  //
  int getMaxRounds();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns whether the board should be printed.
  ///
  /// @return true if board printing is enabled
  //
  bool getBoardPrint();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Toggles board printing on or off.
  //
  void toggleBoardPrint();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Returns the board instance.
  ///
  /// @return Reference to the board
  //
  Board &getBoard();

  Player &attacker();
  const Player &attacker() const;

  Player &defender();
  const Player &defender() const;

  Player &player1();
  const Player &player1() const;

  Player &player2();
  const Player &player2() const;

  const CardsConfig &cardsConfig() const;

  Board &board();
  const Board &board() const;

  const TraitsConfig &traitsConfiig() const;

  Player &currentPlayer();
  const Player &currentPlayer() const;

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Switches the roles of attacker and defender.
  //
  void switchTurn();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Starts the game: prints welcome, draws opening hands, checks for early win.
  //
  void start();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Gets the current round number.
  ///
  /// @return Current round
  //
  int getCurrRound();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Increases the current round counter by 1.
  //
  void increaseCurrRound();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Begins a new round: prints round header, prints board, refills mana, draws cards.
  ///
  /// @param round The current round number
  //
  void beginRound(int round);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Executes the setup phase for both players using the command system.
  //
  void setupPhase();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Executes the battle phase: resolves all creature fights.
  //
  void battlePhase();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Ends the round. Switches roles every second round.
  ///
  /// @param round The round number
  //
  void roundEnd(int round);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Final phase of the game: checks win condition, prints results.
  //
  void finalPhase();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Prints a decorative round header to the console.
  ///
  /// @param round Current round number
  //
  void printRoundHeader(int round);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Draws one card for each player. Ends game if a player cannot draw.
  ///
  /// @return true if both players successfully draw
  //
  bool drawCards();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Marks the game as over.
  //
  void gameOver();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Marks the game as quit manually.
  //
  void quit();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Checks whether the player has quit the game.
  ///
  /// @return true if the game was quit
  //
  bool isQuit();

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Resolves one fight in the given board slot.
  ///
  /// @param slotId The slot index
  //
  void resolveFight(int slotId);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Handles the resolution of a creature-versus-creature battle.
  ///
  /// @param att_card Attacking card
  /// @param def_card Defending card
  /// @param att_player Attacking player
  /// @param def_player Defending player
  /// @param slot_id Slot index where the fight occurs
  //
  void resolveCreatureFight(std::shared_ptr<Card> att_card, std::shared_ptr<Card> def_card,
                            Player &att_player, Player &def_player, int slot_id);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Performs a single attack from attacker to defender, applying traits.
  ///
  /// @param att_card The attacking card
  /// @param def_card The defending card
  /// @param def_player The defending player
  //
  void performAttack(std::shared_ptr<Card> att_card, std::shared_ptr<Card> def_card, Player &def_player);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Moves defeated creatures to graveyard after fight resolution.
  ///
  /// @param att_card Attacking card
  /// @param def_card Defending card
  /// @param slot_id Slot index
  //
  void cleanupAfterFight(std::shared_ptr<Card> att_card, std::shared_ptr<Card> def_card, int slot_id);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Moves a creature from board to the graveyard.
  ///
  /// @param player The player owning the card
  /// @param slot_index The slot index on the board
  /// @param zone The zone from which the card is removed
  //
  void moveToGraveyard(Player &player, int slot_index, ZoneType zone);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Moves temporary creatures to the graveyard.
  ///
  /// @param player The player whose temporary creatures are moved
  //
  void moveTemporaryCreaturesToGraveyard(Player &player);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Revives creatures with "Undying" trait after the battle phase.
  ///
  /// @param player The player whose creatures may revive
  //
  void reviveUndyingCreatures(Player &player);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Appends a string to the game config file (e.g. winner message).
  ///
  /// @param line The string to write
  //
  void appendToGameConfig(std::string line);

  //-------------------------------------------------------------------------------------------------------------------
  ///
  /// Validates whether the loaded config files are usable.
  ///
  /// @return true if all required configs are valid
  //
  bool isValid();
};

#endif // GAME_HPP
