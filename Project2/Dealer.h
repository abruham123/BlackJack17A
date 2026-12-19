/* 
 * File:   Dealer.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Dealer class specification. One dealer, one Hand object.
 */

#ifndef DEALER_H
#define DEALER_H

#include "Hand.h"
#include "Deck.h"

class Dealer {
    private:
        Hand hand;

    public:
        Dealer();
        Dealer(int maxCards);
        ~Dealer();
        void clearHand();
        void takeCard(Card c);
        void play(Deck &deck, bool hitSoft17);
        void showUpCard() const;
        void showHand() const;
        int getValue() const;
        bool hasBlackjack() const;
        const Hand &getHand() const { return hand; }  // inline
};

#endif /* DEALER_H */
