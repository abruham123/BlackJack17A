/* 
 * File:   Hand.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Hand class implementation. Scores a blackjack hand.
 */

#include "Hand.h"
#include <iostream>
using namespace std;

Hand::Hand() {
    maxCards = 12;
    nCards = 0;
    wager = 0.0f;
    cards = new Card[maxCards];
}

Hand::Hand(int mx) {
    maxCards = (mx >= 2) ? mx : 2;
    nCards = 0;
    wager = 0.0f;
    cards = new Card[maxCards];
}

Hand::~Hand() {
    delete [] cards;
    cards = nullptr;
}

void Hand::clear() {
    nCards = 0;
    wager = 0.0f;
}

void Hand::addCard(Card c) {
    if (nCards < maxCards) {
        cards[nCards] = c;
        nCards++;
    }
}

void Hand::setWager(float bet) {
    wager = (bet > 0.0f) ? bet : 0.0f;
}

void Hand::display() const {
    for (int i = 0; i < nCards; i++) {
        cout << cards[i].face() << cards[i].suit() << " ";
    }
}

int Hand::getValue() const {
    int total = 0;
    int aces = 0;
    for (int i = 0; i < nCards; i++) {
        total += static_cast<int>(cards[i].value());
        if (cards[i].face() == 'A') aces++;
    }
    if (aces > 0 && total + 10 <= 21) total += 10;
    return total;
}

bool Hand::isSoft() const {
    int total = 0;
    int aces = 0;
    for (int i = 0; i < nCards; i++) {
        total += static_cast<int>(cards[i].value());
        if (cards[i].face() == 'A') aces++;
    }
    return (aces > 0 && total + 10 <= 21);
}

bool Hand::isPair() const {
    if (nCards != 2) return false;
    return cards[0].value() == cards[1].value();
}

bool Hand::isBust() const {
    return getValue() > 21;
}

Card Hand::getCard(int i) const {
    if (i < 0 || i >= nCards) return Card();
    return cards[i];
}

void Hand::dropLast() {
    if (nCards > 0) nCards--;
}

void Hand::setMax(int mx) {
    delete [] cards;
    maxCards = (mx >= 2) ? mx : 2;
    nCards = 0;
    wager = 0.0f;
    cards = new Card[maxCards];
}
