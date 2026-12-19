/* 
 * File:   Card.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Card class implementation. Face, suit, and value come from
 *          the stored index, matching Project 1 helpers.
 */

#include "Card.h"

Card::Card() {
    crdNum = 0;
}

Card::Card(unsigned char n) {
    crdNum = n % 52;
}

void Card::setCrdNm(unsigned char n) {
    crdNum = n % 52;
}

char Card::value() const {
    int n = crdNum;
    n %= 13;
    n++;
    if (n > 10) n = 10;   // J/Q/K count as 10
    return static_cast<char>(n);
}

char Card::face() const {
    int n = crdNum % 52;
    char faces[] = {'A','2','3','4','5','6','7','8','9','T','J','Q','K'};
    return faces[n % 13];
}

char Card::suit() const {
    int n = crdNum % 52;
    char suits[] = {'S','D','C','H'};
    return suits[n / 13];
}
