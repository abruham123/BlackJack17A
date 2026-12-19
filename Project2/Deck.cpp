/* 
 * File:   Deck.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Deck class implementation. Builds, shuffles, and deals cards.
 */

#include "Deck.h"
#include <iostream>
#include <cstdlib>
using namespace std;

int Deck::objCount = 0;

Deck::Deck() {
    nCards = 52;
    nShufle = 7;
    nDelt = 0;
    card = new Card[nCards];
    fill();
    objCount++;
}

Deck::Deck(int n) {
    nCards = (n >= 1) ? n : 52;
    nShufle = 7;
    nDelt = 0;
    card = new Card[nCards];
    fill();
    objCount++;
}

Deck::Deck(const Deck &other) {
    nCards = other.nCards;
    nShufle = other.nShufle;
    nDelt = other.nDelt;
    card = new Card[nCards];
    for (int i = 0; i < nCards; i++) {
        card[i] = other.card[i];
    }
    objCount++;
}

Deck::~Deck() {
    delete [] card;
    card = nullptr;
    objCount--;
}

Deck &Deck::operator=(const Deck &other) {
    if (this == &other) return *this;
    delete [] card;
    nCards = other.nCards;
    nShufle = other.nShufle;
    nDelt = other.nDelt;
    card = new Card[nCards];
    for (int i = 0; i < nCards; i++) {
        card[i] = other.card[i];
    }
    return *this;
}

void Deck::fill() {
    for (int i = 0; i < nCards; i++) {
        card[i].setCrdNm(static_cast<unsigned char>(i % 52));
    }
    nDelt = 0;
}

void Deck::shuffle() {
    for (int pass = 1; pass <= nShufle; pass++) {
        for (int i = nCards - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            Card temp = card[i];
            card[i] = card[j];
            card[j] = temp;
        }
    }
    nDelt = 0;
}

Card Deck::deal() {
    if (nDelt >= nCards) {
        shuffle();
    }
    return card[nDelt++];
}

void Deck::display(int perLine) const {
    if (perLine < 1) perLine = 13;
    cout << endl;
    for (int i = 0; i < nCards; i++) {
        cout << card[i].face() << card[i].suit() << " ";
        if (i % perLine == (perLine - 1)) cout << endl;
    }
    cout << endl;
}
