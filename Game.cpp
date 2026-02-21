#include "Game.hpp"
#include "QuitCommand.hpp"
#include "StatusCommand.hpp"
#include "CreatureCommand.hpp"
#include "BattleCommand.hpp"
#include "BoardCommand.hpp"
#include "RedrawCommand.hpp"
#include "InfoCommand.hpp"
#include "SpellCommand.hpp"
#include "HandCommand.hpp"
#include "HelpCommand.hpp"
#include "GraveyardCommand.hpp"
#include "DoneCommand.hpp"
#include <fstream>

Game::Game(std::string game_config_path, std::string msg_config_path, std::string cards_config_path,
           std::string traits_config_path, std::string help_config_path)
    : player1_(1), player2_(2),
      attacker_(&player1_), defender_(&player2_),
      current_player_(nullptr),
      winner_(nullptr),
      end_type_(EndType::DEFAULT),
      config_parser_(game_config_path, msg_config_path, cards_config_path, traits_config_path),
      game_config_path_{game_config_path},
      msg_config_path_{msg_config_path},
      game_config_(),
      msg_config_(),
      help_config_(help_config_path),
      board_(*this),
      game_over_(false),
      board_print_(true),
      is_quit_(false),
      curr_round_(0)
{
  game_config_.setConfig(config_parser_.getConfig(game_config_path), game_config_path_);
  msg_config_.setConfig(config_parser_.getConfig(msg_config_path), msg_config_path);
  cards_config_.setConfig(config_parser_.getConfig(cards_config_path));
  traits_config_.setConfig(config_parser_.getConfig(traits_config_path));
  initPlayers();
}

void Game::initPlayers()
{
  int player_health = game_config_.getPlayerHealth();
  int mana_size = game_config_.getManaPool();
  player1_.setHealth(player_health);
  player1_.setCurrentHealth(player_health);
  player1_.setManaSize(mana_size);

  player2_.setHealth(player_health);
  player2_.setCurrentHealth(player_health);
  player2_.setManaSize(mana_size);

  auto deck1 = Utils::separateString(game_config_.getDeckString(1), ';');
  auto deck2 = Utils::separateString(game_config_.getDeckString(2), ';');

  addPlayerCards(player1_, deck1);
  addPlayerCards(player2_, deck2);
}

void Game::addPlayerCards(Player &player, std::vector<std::string> deck)
{
  for (const auto &card_id : deck)
  {
    player.getDeck().addCard(cards_config_.getCard(card_id));
  }
}

void Game::printMsg(const std::string &key)
{
  if (key.empty())
    return;

  char prefix = key[0];
  switch (prefix)
  {
  case 'I':
    std::cout << "[INFO] ";
    break;
  case 'E':
    std::cout << "[ERROR] ";
    break;
  default:
    break;
  }

  std::cout << msg_config_.getMessage(key) << '\n';
}

void Game::printRoundHeader(int round)
{
  std::cout << std::endl;
  printMsg("D_BORDER_D");
  std::cout << "                                         ROUND " << round << std::endl;
  printMsg("D_BORDER_D");
}

void Game::start()
{
  printMsg("D_BORDER_D");
  printMsg("D_WELCOME");
  printMsg("D_BORDER_D");

  constexpr int OPENING_HAND = 6;

  for (int i = 0; i < OPENING_HAND; ++i)
  {
    if (!player1_.drawCard())
    {
      winner_ = &player2_;
      end_type_ = EndType::END_DRAW_CARD;
      game_over_ = true;
      return;
    }
  }

  for (int i = 0; i < OPENING_HAND; ++i)
  {
    if (!player2_.drawCard())
    {
      winner_ = &player1_;
      end_type_ = EndType::END_DRAW_CARD;
      game_over_ = true;
      return;
    }
  }
}

void Game::beginRound(int round)
{
  printRoundHeader(round);
  if (board_print_)
  {
    board_.printBoard(defender(), attacker());
  }

  // mana_size_++, refill
  if (round % 2 == 1)
  {
    player1_.increaseManaSize();
    player1_.refillMana();

    player2_.increaseManaSize();
    player2_.refillMana();
  }

  if (!drawCards())
  {
    game_over_ = true;
  }
}

bool Game::drawCards()
{
  if (!attacker().drawCard())
  {
    winner_ = &defender();
    end_type_ = EndType::END_DRAW_CARD;
    return false;
  }

  if (!defender().drawCard())
  {
    winner_ = &attacker();
    end_type_ = EndType::END_DRAW_CARD;
    return false;
  }
  return true;
}

void Game::setupPhase()
{
  auto playTurn = [this](Player &current)
  {
    current_player_ = &current;

    CommandParser parser(this);
    parser.registerCommand("quit", std::make_shared<QuitCommand>(this));
    parser.registerCommand("status", std::make_shared<StatusCommand>(this));
    parser.registerCommand("creature", std::make_shared<CreatureCommand>(this));
    parser.registerCommand("battle", std::make_shared<BattleCommand>(this));
    parser.registerCommand("board", std::make_shared<BoardCommand>(this));
    parser.registerCommand("redraw", std::make_shared<RedrawCommand>(this));
    parser.registerCommand("info", std::make_shared<InfoCommand>(this));
    parser.registerCommand("spell", std::make_shared<SpellCommand>(this));
    parser.registerCommand("hand", std::make_shared<HandCommand>(*this));
    parser.registerCommand("graveyard", std::make_shared<GraveyardCommand>(this));
    parser.registerCommand("done", std::make_shared<DoneCommand>(this));
    parser.registerCommand("help", std::make_shared<HelpCommand>(help_config_, this));

    std::string line;
    while (!game_over_)
    {
      std::cout << '\n'
                << 'P' << current.getID()
                << "> "
                << std::flush;

      if (!std::getline(std::cin, line))
      {
        gameOver();
        quit();
        break;
      }

      line = Utils::stringToLower(Utils::trim(line));
      parser.execute(line);

      if (line == "done")
      {
        break;
      }
    }
  };

  playTurn(attacker());
  if (!game_over_)
  {
    playTurn(defender());
  }
}

void Game::battlePhase()
{
  std::cout << '\n';
  printMsg("D_BORDER_BATTLE_PHASE");

  int slotId = -1;
  for (slotId = 1; slotId <= 7; ++slotId)
  {
    std::cout << "---------------------------------------- SLOT "
              << slotId
              << " -----------------------------------------\n";

    if (!board_.occupiedInBattle(attacker().getID(), slotId))
    {
      continue;
    }

    resolveFight(slotId);
    if (player1_.getCurrentHealth() <= 0 && player2_.getCurrentHealth() <= 0)
    {
      winner_ = nullptr;
      end_type_ = EndType::END_PLAYER_DEFEATED;
      game_over_ = true;
      return;
    }

    if (player1_.getCurrentHealth() <= 0)
    {
      winner_ = &player2_;
      end_type_ = EndType::END_PLAYER_DEFEATED;
      game_over_ = true;
      return;
    }

    if (player2_.getCurrentHealth() <= 0)
    {
      winner_ = &player1_;
      end_type_ = EndType::END_PLAYER_DEFEATED;
      game_over_ = true;
      return;
    }
  }

  printMsg("D_BORDER_BATTLE_END");

  board_.moveTemporaryCreaturesToGraveyard(player1_);
  board_.moveTemporaryCreaturesToGraveyard(player2_);

  board_.moveCreatureBackToField(player1_);
  board_.moveCreatureBackToField(player2_);

  reviveUndyingCreatures(player1_);
  reviveUndyingCreatures(player2_);
}

void Game::roundEnd(int round)
{
  if (round % 2 == 1)
  {
    switchTurn();
  }
}

void Game::finalPhase()
{
  bool is_tie = false;

  if (end_type_ == EndType::DEFAULT)
  {
    end_type_ = EndType::END_MAX_ROUNDS;

    int player1_hp = player1_.getCurrentHealth();
    int player2_hp = player2_.getCurrentHealth();

    if (player1_hp > player2_hp)
    {
      winner_ = &player1_;
    }
    else if (player2_hp > player1_hp)
    {
      winner_ = &player2_;
    }
    else
    {
      is_tie = true;
    }
  }
  else if (end_type_ == EndType::END_PLAYER_DEFEATED && winner_ == nullptr)
  {
    is_tie = true;
  }

  std::cout << std::endl;
  printMsg("D_BORDER_GAME_END");

  switch (end_type_)
  {
  case EndType::END_PLAYER_DEFEATED:
    printMsg("D_END_PLAYER_DEFEATED");
    break;
  case EndType::END_DRAW_CARD:
    printMsg("D_END_DRAW_CARD");
    break;
  case EndType::END_MAX_ROUNDS:
    printMsg("D_END_MAX_ROUNDS");
    break;
  default:
    break;
  }

  if (is_tie)
  {
    printMsg("D_TIE");
    printMsg("D_BORDER_D");
    appendToGameConfig(msg_config_.getMessage("D_TIE"));
    return;
  }

  std::string message = "Player " + std::to_string(winner_->getID()) + " has won! Congratulations!";
  std::cout << message << std::endl;
  printMsg("D_BORDER_D");
  appendToGameConfig(message);
}

void Game::performAttack(std::shared_ptr<Card> att_card, std::shared_ptr<Card> def_card, Player &def_player)
{
  int attack_value = att_card->getAttack();
  bool brutal = att_card->hasTrait("B");
  bool lifesteal = att_card->hasTrait("L");
  bool venomous = att_card->hasTrait("V");

  int prev_hp = def_card->getHealth();
  def_card->setHealth(prev_hp - attack_value);

  if (brutal && (prev_hp - attack_value) <= 0)
  {
    printMsg("I_BRUTAL");
    int excess = -(prev_hp - attack_value);
    if (excess > 0)
    {
      def_player.setCurrentHealth(def_player.getCurrentHealth() - excess);
    }
  }

  if (lifesteal && attack_value > 0)
  {
    printMsg("I_LIFESTEAL");
    att_card->setHealth(att_card->getHealth() + 2);
  }

  if (venomous && attack_value > 0)
  {
    printMsg("I_VENOMOUS");
    def_card->addTrait("P");
  }
}

void Game::cleanupAfterFight(std::shared_ptr<Card> att_card, std::shared_ptr<Card> def_card, int slot_id)
{
  if (def_card->getHealth() <= 0)
  {
    moveToGraveyard(defender(), slot_id, ZoneType::Battle);
  }

  if (att_card->getHealth() <= 0)
  {
    moveToGraveyard(attacker(), slot_id, ZoneType::Battle);
  }
}

void Game::resolveCreatureFight(std::shared_ptr<Card> att_card, std::shared_ptr<Card> def_card, Player &att_player,
                                Player &def_player, int slot_id)
{
  printMsg("I_FIGHT");
  bool att_FS = att_card->hasTrait("F");
  bool def_FS = def_card->hasTrait("F");

  if (att_FS && !def_FS)
  {
    printMsg("D_ATTACK_1");
    printMsg("I_FIRST_STRIKE");
    performAttack(att_card, def_card, def_player);

    if (def_card->getHealth() > 0)
    {
      printMsg("D_ATTACK_2");
      performAttack(def_card, att_card, att_player);
    }
  }
  else if (def_FS && !att_FS)
  {
    printMsg("D_ATTACK_1");
    printMsg("I_FIRST_STRIKE");
    performAttack(def_card, att_card, att_player);

    if (att_card->getHealth() > 0)
    {
      printMsg("D_ATTACK_2");
      performAttack(att_card, def_card, def_player);
    }
  }
  else
  {
    printMsg("D_ATTACK_1");
    performAttack(att_card, def_card, def_player);
    printMsg("D_ATTACK_2");
    performAttack(def_card, att_card, att_player);
  }

  cleanupAfterFight(att_card, def_card, slot_id);
}

void Game::resolveFight(int slot_id)
{
  auto &att_player = attacker();
  auto &def_player = defender();

  auto att_card = board_.slot(att_player, ZoneType::Battle, slot_id).card();

  if (!att_card)
    return;

  auto def_card = board_.slot(def_player, ZoneType::Battle, slot_id).card();

  if (!def_card)
  {
    printMsg("I_DIRECT");
    int dmg = att_card->getAttack();
    def_player.setCurrentHealth(def_player.getCurrentHealth() - dmg);

    if (def_player.getCurrentHealth() <= 0)
    {
      end_type_ = EndType::END_PLAYER_DEFEATED;
      winner_ = &att_player;
      game_over_ = true;
    }
    return;
  }

  resolveCreatureFight(att_card, def_card, att_player, def_player, slot_id);
}

void Game::moveToGraveyard(Player &player, int slot_index, ZoneType zone)
{
  auto card = board_.slot(player.getID(), zone, slot_index).getAndRemoveCreature();

  player.getGraveyard().addCard(card);
}

void Game::reviveUndyingCreatures(Player &player)
{
  board_.resolveUndyingReentry(player);
}

// from: https://www.geeksforgeeks.org/cpp-program-to-append-a-string-in-an-existing-file/
// begin
void Game::appendToGameConfig(std::string line)
{
  std::ofstream config_file;

  config_file.open(game_config_path_, std::ios::app);

  if (!config_file)
  {
    printMsg("I_FILE_WRITE_FAILED");
  }
  else
  {
    config_file << "\n"
                << line << "\n";
  }
}
// begin

bool Game::isValid()
{
  if (!game_config_.isValid())
  {
    std::cout << "[ERROR] Invalid file (" << game_config_path_ << ").\n";
  }
  else if (!msg_config_.isValid())
  {
    std::cout << "[ERROR] Invalid file (" << msg_config_path_ << ").\n";
  }

  return game_config_.isValid() && msg_config_.isValid();
}

Board &Game::getBoard()
{
  return board_;
}

Player &Game::attacker()
{
  return *attacker_;
}
const Player &Game::attacker() const
{
  return *attacker_;
}

Player &Game::defender()
{
  return *defender_;
}
const Player &Game::defender() const
{
  return *defender_;
}

Player &Game::player1()
{
  return player1_;
}
const Player &Game::player1() const
{
  return player1_;
}

Player &Game::player2()
{
  return player2_;
}
const Player &Game::player2() const
{
  return player2_;
}

const CardsConfig &Game::cardsConfig() const
{
  return cards_config_;
}

Board &Game::board()
{
  return board_;
}
const Board &Game::board() const
{
  return board_;
}

const TraitsConfig &Game::traitsConfiig() const
{
  return traits_config_;
}

Player &Game::currentPlayer()
{
  return *current_player_;
}
const Player &Game::currentPlayer() const
{
  return *current_player_;
}

int Game::getCurrRound()
{
  return curr_round_;
}

void Game::increaseCurrRound()
{
  curr_round_++;
}

bool Game::isGameOver()
{
  return game_over_;
}

int Game::getMaxRounds()
{
  return game_config_.getMaxRounds();
}

bool Game::getBoardPrint()
{
  return board_print_;
}

void Game::toggleBoardPrint()
{
  board_print_ = !board_print_;
}

void Game::gameOver()
{
  game_over_ = true;
}

void Game::quit()
{
  is_quit_ = true;
}

bool Game::isQuit()
{
  return is_quit_;
}

void Game::switchTurn()
{
  std::swap(attacker_, defender_);
}
