/* 
 * File:   Dealer.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Dealer class implementation. Draws until the 17 rule says stand.
 */

#include "Dealer.h"
#include <iostream>
using namespace std;

Dealer::Dealer() : Player("Dealer", 1, 12, 1.0f) {
}

Dealer::Dealer(int maxCards) : Player("Dealer", 1, maxCards, 1.0f) {
}

Dealer::~Dealer() {
}

void Dealer::clearHand() {
    clearHands();
}

void Dealer::takeCard(Card c) {
    hit(0, c);
}

void Dealer::play(Deck &deck, bool hitSoft17) {
    while (true) {
        int v = getValue();
        if (v < 17) {
            hit(0, deck.deal());
        } else if (v > 17) {
            break;
        } else if (hitSoft17 && Player::getHand(0).isSoft()) {
            hit(0, deck.deal());
        } else {
            break;
        }
    }
}

void Dealer::showUpCard() const {
    Card up = Player::getHand(0).getCard(0);
    cout << "Dealer: " << up.face() << up.suit() << " ??\n";
}

void Dealer::showHand() const {
    cout << "Dealer: " << Player::getHand(0) << "\n";
}

void Dealer::show() const {
    showHand();
}

int Dealer::getValue() const {
    return Player::getHand(0).getValue();
}

bool Dealer::hasBlackjack() const {
    return (Player::getHand(0).getNCards() == 2 && Player::getHand(0).getValue() == 21);
}
