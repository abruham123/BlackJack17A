/* 
 * File:   GameConfig.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: GameConfig class implementation. Binary read/write of rules.
 */

#include "GameConfig.h"
#include <iostream>
using namespace std;

const float GameConfig::DEFAULT_BJ_PAY = 1.5f;

GameConfig::GameConfig() {
    nDecks = 1;
    hitSoft17 = false;
    bjPay = DEFAULT_BJ_PAY;
}

GameConfig::GameConfig(int decks, bool hitSoft, float pay) {
    setConfig(decks, hitSoft, pay);
}

void GameConfig::setConfig(int decks, bool hitSoft, float pay) {
    nDecks = (decks < 1) ? 1 : decks;
    hitSoft17 = hitSoft;
    bjPay = (pay > 0.0f) ? pay : DEFAULT_BJ_PAY;
}

bool GameConfig::save(fstream &out) const {
    out.write(reinterpret_cast<const char *>(&nDecks), sizeof(int));
    out.write(reinterpret_cast<const char *>(&hitSoft17), sizeof(bool));
    out.write(reinterpret_cast<const char *>(&bjPay), sizeof(float));
    return static_cast<bool>(out);
}

bool GameConfig::load(fstream &in) {
    in.read(reinterpret_cast<char *>(&nDecks), sizeof(int));
    in.read(reinterpret_cast<char *>(&hitSoft17), sizeof(bool));
    in.read(reinterpret_cast<char *>(&bjPay), sizeof(float));
    return static_cast<bool>(in);
}

void GameConfig::display() const {
    cout << "Decks=" << nDecks
         << "  soft17=" << (hitSoft17 ? "hit" : "stand")
         << "  BJ pays " << bjPay << endl;
}
