/* 
 * File:   Deck.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Deck class specification. Shoe of Card objects on the heap.
 *          Version 2 adds a copy constructor and a static object count.
 */

#ifndef DECK_H
#define DECK_H

#include "Card.h"

class Deck {
    private:
        int nCards;     // 52 * number of decks
        int nShufle;    // shuffle passes
        int nDelt;      // next deal index
        Card *card;     // array of Card objects
        static int objCount;

    public:
        Deck();                 // one 52-card deck
        Deck(int n);            // n cards
        Deck(const Deck &other);
        ~Deck();
        Deck &operator=(const Deck &other);
        void fill();
        void shuffle();
        Card deal();
        void display(int perLine) const;
        int getNCards() const { return nCards; }   // inline
        int getNDelt()  const { return nDelt; }
        static int getObjCount() { return objCount; }
};

#endif /* DECK_H */
