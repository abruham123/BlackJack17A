/* 
 * File:   Table.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Table class specification. Aggregates GameConfig, Deck,
 *          Dealer, and Player. Those objects can also exist on their own.
 */

#ifndef TABLE_H
#define TABLE_H

#include "GameConfig.h"
#include "Deck.h"
#include "Dealer.h"
#include "Player.h"

class Table {
    private:
        GameConfig cfg;
        Deck deck;
        Dealer dealer;
        Player player;

    public:
        Table();
        Table(const GameConfig &config, int maxHands, int maxCards, float bank);
        GameConfig &getConfig() { return cfg; }
        Deck &getDeck() { return deck; }
        Dealer &getDealer() { return dealer; }
        Player &getPlayer() { return player; }
        const GameConfig &getConfig() const { return cfg; }
        const Deck &getDeck() const { return deck; }
        const Dealer &getDealer() const { return dealer; }
        const Player &getPlayer() const { return player; }
        void startRound(float bet);
        void dealOpening();
};

#endif /* TABLE_H */
