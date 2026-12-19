/* 
 * File:   Hand.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Hand class specification. One seat: cards, count, and wager.
 */

#ifndef HAND_H
#define HAND_H

#include "Card.h"

class Hand {
    private:
        Card *cards;    // heap array of Card objects
        int nCards;
        int maxCards;
        float wager;

    public:
        Hand();                    // default seat, 12-card room
        Hand(int mx);              // seat with a chosen max
        ~Hand();
        void clear();
        void addCard(Card c);
        void setWager(float bet);
        void display() const;
        int getValue() const;      // Ace 1 or 11
        bool isSoft() const;
        bool isPair() const;
        bool isBust() const;
        int getNCards() const { return nCards; }     // inline
        int getMaxCards() const { return maxCards; }
        float getWager() const { return wager; }
        Card getCard(int i) const;
        void dropLast();           // used when splitting a pair
        void setMax(int mx);       // rebuild the card array
};

#endif /* HAND_H */
