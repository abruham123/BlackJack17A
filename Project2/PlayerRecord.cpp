/* 
 * File:   PlayerRecord.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: PlayerRecord class implementation. Binary save of one player.
 */

#include "PlayerRecord.h"
#include <iostream>
#include <cstring>
using namespace std;

PlayerRecord::PlayerRecord() {
    name[0] = '\0';
    bankroll = 0.0f;
    games = 0;
    wins = 0;
    losses = 0;
}

PlayerRecord::PlayerRecord(const char nm[], float bank, int g, int w, int l) {
    setRecord(nm, bank, g, w, l);
}

void PlayerRecord::setRecord(const char nm[], float bank, int g, int w, int l) {
    strncpy(name, nm, 31);
    name[31] = '\0';
    bankroll = bank;
    games = g;
    wins = w;
    losses = l;
}

bool PlayerRecord::save(fstream &out) const {
    out.write(name, 32);
    out.write(reinterpret_cast<const char *>(&bankroll), sizeof(float));
    out.write(reinterpret_cast<const char *>(&games), sizeof(int));
    out.write(reinterpret_cast<const char *>(&wins), sizeof(int));
    out.write(reinterpret_cast<const char *>(&losses), sizeof(int));
    return static_cast<bool>(out);
}

bool PlayerRecord::load(fstream &in) {
    in.read(name, 32);
    name[31] = '\0';
    in.read(reinterpret_cast<char *>(&bankroll), sizeof(float));
    in.read(reinterpret_cast<char *>(&games), sizeof(int));
    in.read(reinterpret_cast<char *>(&wins), sizeof(int));
    in.read(reinterpret_cast<char *>(&losses), sizeof(int));
    return static_cast<bool>(in);
}

void PlayerRecord::display() const {
    cout << name << "  $" << bankroll
         << "  W/L=" << wins << "/" << losses
         << "  games=" << games << endl;
}
