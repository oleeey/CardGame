#include "Deck.hpp"
#include <algorithm>

void Deck::addCard(std::shared_ptr<Card> new_card)
{
  cards_.push_back(std::move(new_card));
}

std::shared_ptr<Card> Deck::popTop()
{
    if (cards_.empty()) return nullptr;

    auto card = std::move(cards_.front());
    cards_.erase(cards_.begin());
    return card;
}

std::shared_ptr<Card> Deck::at(std::size_t idx) const
{
  return idx < cards_.size() ? cards_[idx] : nullptr;
}

std::shared_ptr<Card> Deck::popAt(std::size_t idx)
{
  if (idx >= cards_.size())
    return nullptr;
  auto ptr = std::move(cards_[idx]);
  cards_.erase(cards_.begin() + idx);
  return ptr;
}

bool Deck::removeCard(const std::shared_ptr<Card>& card)
{
  auto it = std::find(cards_.begin(), cards_.end(), card);
  if (it != cards_.end())
  {
    cards_.erase(it);
    return true;
  }
  return false;
}