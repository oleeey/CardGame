#include "HandCommand.hpp"
#include "Game.hpp"

HandCommand::HandCommand(Game &game) : game_{game} {}

void HandCommand::execute(const std::vector<std::string>& args)
{
  constexpr int card_ascii_rows   = 4;
  constexpr int cards_per_row     = 7;
  const     int indent_width      = 4;
  const     int gap_between_cards = 3;

  if (!args.empty())
  {
    game_.printMsg("E_INVALID_PARAM_COUNT");
    return;
  }

  auto&  player           = game_.currentPlayer();
  size_t hand_card_count  = player.getHand().size();

  game_.printMsg("D_BORDER_HAND");

  if (hand_card_count == 0)
  {
    game_.printMsg("D_BORDER_D");
    return;
  }

  for (size_t start_idx = 0; start_idx < hand_card_count; start_idx += cards_per_row)
  {
    for (int ascii_row = 0; ascii_row < card_ascii_rows; ++ascii_row)
    {
      size_t cards_left   = hand_card_count - start_idx;
      size_t cards_in_row = std::min(cards_left, static_cast<size_t>(cards_per_row));

      if (cards_in_row == 0)
      {
        break;
      }

      std::cout << std::string(indent_width, ' ');
  
      for (size_t k = 0; k < cards_in_row; ++k)
      {
        auto card = player.getHand().at(start_idx + k);
        std::cout << card->getCardLines().at(ascii_row);
        if (k + 1 < cards_in_row)
        {
          std::cout << std::string(gap_between_cards, ' ');
        }
      }
      std::cout << '\n';
    }
  }
  game_.printMsg("D_BORDER_D");
}
