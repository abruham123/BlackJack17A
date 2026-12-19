/* 
 * File:   Player.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Player class implementation. Betting, splits, and the
 *          session win/lose counters.
 */

#include "Player.h"
#include <iostream>
#include <cstring>
using namespace std;

Player::Player() {
    name[0] = '\0';
    displayName = "";
    bankroll = 100.0f;
    maxHands = 4;
    nHands = 1;
    wins = 0;
    losses = 0;
    games = 0;
    hands = new Hand[maxHands];
}

Player::Player(const char nm[], int mxHands, int mxCards, float bank) {
    maxHands = (mxHands >= 1) ? mxHands : 1;
    nHands = 1;
    wins = 0;
    losses = 0;
    games = 0;
    bankroll = (bank > 0.0f) ? bank : 0.0f;
    setName(nm);
    hands = new Hand[maxHands];
    for (int i = 0; i < maxHands; i++) {
        hands[i].setMax(mxCards);
    }
}

Player::~Player() {
    delete [] hands;
    hands = nullptr;
}

void Player::setName(const char nm[]) {
    strncpy(name, nm, 31);
    name[31] = '\0';
    displayName = string(name);
}

void Player::clearHands() {
    for (int i = 0; i < maxHands; i++) {
        hands[i].clear();
    }
    nHands = 1;
}

void Player::startRound(float bet) {
    clearHands();
    hands[0].setWager(bet);
    bankroll -= bet;
}

bool Player::canPlay() const {
    return bankroll > 0.0f;
}

bool Player::canDouble(int seat) const {
    if (seat < 0 || seat >= nHands) return false;
    return bankroll >= hands[seat].getWager();
}

bool Player::canSplit(int seat) const {
    if (seat != 0) return false;
    if (nHands >= maxHands) return false;
    if (!hands[0].isPair()) return false;
    return bankroll >= hands[0].getWager();
}

void Player::hit(int seat, Card c) {
    if (seat >= 0 && seat < nHands) {
        hands[seat].addCard(c);
    }
}

void Player::stand() {
    // Stand is a no-op on the player object; main ends the turn.
}

bool Player::doubleDown(int seat, Card c) {
    if (!canDouble(seat)) return false;
    bankroll -= hands[seat].getWager();
    hands[seat].setWager(hands[seat].getWager() * 2.0f);
    hands[seat].addCard(c);
    return true;
}

bool Player::split(Card extra0, Card extra1) {
    if (!canSplit(0)) return false;
    bankroll -= hands[0].getWager();
    hands[1].setWager(hands[0].getWager());
    Card second = hands[0].getCard(1);
    hands[0].dropLast();
    hands[1].addCard(second);
    hands[0].addCard(extra0);
    hands[1].addCard(extra1);
    nHands = 2;
    return true;
}

void Player::addMoney(float amt) {
    bankroll += amt;
}

void Player::recordWin() {
    wins++;
}

void Player::recordLoss() {
    losses++;
}

void Player::recordGame() {
    games++;
}

void Player::show() const {
    cout << displayName << "  $" << bankroll
         << "  W/L: " << wins << "/" << losses
         << "  (games " << games << ")\n";
}

void Player::showHand(int seat) const {
    if (seat < 0 || seat >= nHands) return;
    hands[seat].display();
    cout << "(" << hands[seat].getValue() << ")";
}

Hand &Player::getHand(int seat) {
    return hands[seat];
}

const Hand &Player::getHand(int seat) const {
    return hands[seat];
}
