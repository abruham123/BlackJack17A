/* 
 * File:   Dealer.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Dealer class implementation. Draws until the 17 rule says stand.
 */

#include "Dealer.h"
#include <iostream>
using namespace std;

Dealer::Dealer() : hand(12) {
}

Dealer::Dealer(int maxCards) : hand(maxCards) {
}

Dealer::~Dealer() {
    // Hand destructor frees that seat's cards
}

void Dealer::clearHand() {
    hand.clear();
}

void Dealer::takeCard(Card c) {
    hand.addCard(c);
}

void Dealer::play(Deck &deck, bool hitSoft17) {
    while (true) {
        int v = hand.getValue();
        if (v < 17) {
            hand.addCard(deck.deal());
        } else if (v > 17) {
            break;
        } else if (hitSoft17 && hand.isSoft()) {
            hand.addCard(deck.deal());
        } else {
            break;
        }
    }
}

void Dealer::showUpCard() const {
    Card up = hand.getCard(0);
    cout << "Dealer: " << up.face() << up.suit() << " ??\n";
}

void Dealer::showHand() const {
    cout << "Dealer: ";
    hand.display();
    cout << "(" << hand.getValue() << ")\n";
}

int Dealer::getValue() const {
    return hand.getValue();
}

bool Dealer::hasBlackjack() const {
    return (hand.getNCards() == 2 && hand.getValue() == 21);
}
