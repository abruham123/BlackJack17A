/* 
 * File:   Hand.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Hand class specification. One seat: cards, count, and wager.
 *          Version 2 adds copy constructor, [], ==, and a friend <<.
 */

#ifndef HAND_H
#define HAND_H

#include <iostream>
#include "Card.h"
using namespace std;

class Hand {
    private:
        Card *cards;    // heap array of Card objects
        int nCards;
        int maxCards;
        float wager;
        static int objCount;  // how many Hand objects are alive

    public:
        Hand();                    // default seat, 12-card room
        Hand(int mx);              // seat with a chosen max
        Hand(const Hand &other);   // copy constructor: deep copy of cards
        ~Hand();
        Hand &operator=(const Hand &other);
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
        static int getObjCount() { return objCount; }

        // operator[] : read one card by index
        Card operator[](int i) const;
        // operator== : true when both hands have the same blackjack value
        bool operator==(const Hand &right) const;
        // friend << : print faces without making cards public
        friend ostream &operator<<(ostream &out, const Hand &h);
};

#endif /* HAND_H */
