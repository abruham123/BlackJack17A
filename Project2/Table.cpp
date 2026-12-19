/* 
 * File:   Table.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Table class implementation. Owns the aggregated game objects
 *          and deals the opening four cards.
 */

#include "Table.h"

Table::Table()
    : cfg(),
      deck(52),
      dealer(12),
      player("Abraham", 4, 12, 100.0f) {
}

Table::Table(const GameConfig &config, int maxHands, int maxCards, float bank)
    : cfg(config),
      deck(52 * config.getNDecks()),
      dealer(maxCards),
      player("Abraham", maxHands, maxCards, bank) {
}

void Table::startRound(float bet) {
    dealer.clearHand();
    player.startRound(bet);
}

void Table::dealOpening() {
    player.hit(0, deck.deal());
    dealer.takeCard(deck.deal());
    player.hit(0, deck.deal());
    dealer.takeCard(deck.deal());
}
