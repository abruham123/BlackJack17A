/* 
 * File:   Player.h
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Player class specification. Name, bankroll, W/L, and an
 *          array of Hand objects for splits. Version 2 adds a copy
 *          constructor so the Hand array is deep-copied.
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Hand.h"
using namespace std;

class Player {
    private:
        char name[32];       // C-string name
        string displayName;  // std::string copy for printing
        float bankroll;
        Hand *hands;         // array of Hand objects
        int nHands;
        int maxHands;
        int wins;
        int losses;
        int games;

        void copyHands(const Player &other);

    public:
        Player();
        Player(const char nm[], int mxHands, int mxCards, float bank);
        Player(const Player &other);
        ~Player();
        Player &operator=(const Player &other);
        void setName(const char nm[]);
        void clearHands();
        void startRound(float bet);
        bool canPlay() const;
        bool canDouble(int seat) const;
        bool canSplit(int seat) const;
        void hit(int seat, Card c);
        void stand();
        bool doubleDown(int seat, Card c);
        bool split(Card extra0, Card extra1);
        void addMoney(float amt);
        void recordWin();
        void recordLoss();
        void recordGame();
        void show() const;
        void showHand(int seat) const;
        const char *getName() const { return name; }           // inline
        string getDisplayName() const { return displayName; }
        float getBankroll() const { return bankroll; }
        int getNHands() const { return nHands; }
        int getMaxHands() const { return maxHands; }
        int getWins() const { return wins; }
        int getLosses() const { return losses; }
        int getGames() const { return games; }
        Hand &getHand(int seat);
        const Hand &getHand(int seat) const;
};

#endif /* PLAYER_H */
