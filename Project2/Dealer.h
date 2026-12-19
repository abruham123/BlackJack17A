/* 
 * File:   Dealer.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Dealer class specification. Derived from Player, matching
 *          the course pattern that a dealer is a kind of player.
 */

#ifndef DEALER_H
#define DEALER_H

#include "Player.h"
#include "Deck.h"

class Dealer : public Player {
    public:
        Dealer();
        Dealer(int maxCards);
        virtual ~Dealer();
        void clearHand();
        void takeCard(Card c);
        void play(Deck &deck, bool hitSoft17);
        void showUpCard() const;
        void showHand() const;
        virtual void show() const;
        virtual int getValue() const;
        bool hasBlackjack() const;
        const Hand &dealerHand() const { return Player::getHand(0); }
};

#endif /* DEALER_H */
