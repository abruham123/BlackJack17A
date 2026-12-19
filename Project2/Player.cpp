/* 
 * File:   Player.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Player class implementation. Betting, splits, and the
 *          session win/lose counters.
 */

#include "Player.h"
#include <iostream>
using namespace std;

Player::Player() : AbsPlayer() {
    bankroll = 100.0f;
    maxHands = 4;
    nHands = 1;
    wins = 0;
    losses = 0;
    games = 0;
    hands = new Hand[maxHands];
}

Player::Player(const char nm[], int mxHands, int mxCards, float bank) : AbsPlayer() {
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

void Player::copyHands(const Player &other) {
    maxHands = other.maxHands;
    nHands = other.nHands;
    hands = new Hand[maxHands];
    for (int i = 0; i < maxHands; i++) {
        hands[i] = other.hands[i];
    }
}

Player::Player(const Player &other) : AbsPlayer() {
    setName(other.name);
    bankroll = other.bankroll;
    wins = other.wins;
    losses = other.losses;
    games = other.games;
    copyHands(other);
}

Player::~Player() {
    delete [] hands;
    hands = nullptr;
}

Player &Player::operator=(const Player &other) {
    if (this == &other) return *this;
    delete [] hands;
    setName(other.name);
    bankroll = other.bankroll;
    wins = other.wins;
    losses = other.losses;
    games = other.games;
    copyHands(other);
    return *this;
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

void Player::checkBet(float bet) const {
    if (bet <= 0.0f) {
        throw InvalidBet("Bet must be greater than zero.");
    }
    if (bet > bankroll) {
        throw InvalidBet("Bet is larger than the bankroll.");
    }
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

void Player::setBankroll(float bank) {
    bankroll = (bank > 0.0f) ? bank : 0.0f;
}

void Player::setStats(int g, int w, int l) {
    games = (g >= 0) ? g : 0;
    wins = (w >= 0) ? w : 0;
    losses = (l >= 0) ? l : 0;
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

int Player::getValue() const {
    return hands[0].getValue();
}

void Player::showHand(int seat) const {
    if (seat < 0 || seat >= nHands) return;
    cout << hands[seat];
}

Hand &Player::getHand(int seat) {
    return hands[seat];
}

const Hand &Player::getHand(int seat) const {
    return hands[seat];
}
