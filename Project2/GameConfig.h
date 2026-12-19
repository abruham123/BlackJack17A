/* 
 * File:   GameConfig.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: GameConfig class specification. Table rules saved in binary.
 */

#ifndef GAMECONFIG_H
#define GAMECONFIG_H

#include <fstream>
using namespace std;

class GameConfig {
    private:
        int nDecks;
        bool hitSoft17;
        float bjPay;
        static const float DEFAULT_BJ_PAY;  // 3:2, shared by every config

    public:
        GameConfig();
        GameConfig(int decks, bool hitSoft, float pay);
        void setConfig(int decks, bool hitSoft, float pay);
        int getNDecks() const { return nDecks; }          // inline
        bool getHitSoft17() const { return hitSoft17; }
        float getBjPay() const { return bjPay; }
        static float getDefaultBjPay() { return DEFAULT_BJ_PAY; }
        bool save(fstream &out) const;
        bool load(fstream &in);
        void display() const;
};

#endif /* GAMECONFIG_H */
