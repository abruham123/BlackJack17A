/* 
 * File:   main.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Project 2 Version 3 — Chapters 15 and 16 on top of V1/V2.
 *          Inheritance, polymorphism, exceptions, templates, and STL.
 *          Rules stay the same as Project 1.
 */

//System Libraries
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <fstream>
#include <limits>
#include <vector>
using namespace std;

//User Libraries
#include "Card.h"
#include "Deck.h"
#include "Hand.h"
#include "AbsPlayer.h"
#include "Dealer.h"
#include "Player.h"
#include "GameConfig.h"
#include "PlayerRecord.h"
#include "Table.h"
#include "MinMax.h"
#include "SimpleVector.h"

//Global Constants Only, No Global Variables
const bool  HIT_SOFT_17 = false;
const int   MAX_CARDS   = 12;
const int   MAX_HANDS   = 4;

//Function Prototypes
void settleHand(Player &player, const Hand &playerH, const Hand &dealerH,
                bool playerBJ, float bjPay);
char readChoice();
void clearBadInput();
bool readBet(float &bet);
void openSave(fstream &file, const char path[]);
int loadHistory(fstream &file, vector<PlayerRecord> &history);
void showSeats(AbsPlayer *seat[], int nSeat);

//Execution Begins Here
int main(int, char**) {
    srand(static_cast<unsigned int>(time(0)));
    cout << fixed << setprecision(2);

    GameConfig cfg(1, HIT_SOFT_17, GameConfig::getDefaultBjPay());
    fstream cfgFile;
    fstream recFile;
    vector<PlayerRecord> history;

    try {
        openSave(cfgFile, "config.bin");
        openSave(recFile, "players.bin");
    } catch (PlayerRecord::FileError e) {
        cout << e.what() << endl;
        return 1;
    }

    cfgFile.clear();
    cfgFile.seekg(0, ios::end);
    if (cfgFile.tellg() > 0) {
        cfgFile.seekg(0);
        cfg.load(cfgFile);
        cout << "Loaded saved rules: ";
        cfg.display();
    } else {
        cfg.save(cfgFile);
    }

    int nSaved = loadHistory(recFile, history);
    float startBank = 100.0f;
    if (nSaved > 0) {
        cout << "Previous sessions:\n";
        SimpleVector<PlayerRecord> snap(nSaved);
        for (int i = 0; i < nSaved; i++) {
            history[i].display();
            snap[i] = history[i];
        }
        startBank = snap[nSaved - 1].getBankroll();
        if (startBank <= 0.0f) startBank = 100.0f;
        cout << "Continuing from last bankroll $" << startBank << "\n";
    }

    Table table(cfg, MAX_HANDS, MAX_CARDS, startBank);
    if (nSaved > 0) {
        table.getPlayer().setStats(history.back().getGames(),
                                   history.back().getWins(),
                                   history.back().getLosses());
    }
    table.getDeck().shuffle();

    cout << "\n===== BLACKJACK Project 2 v3 =====\n";
    cout << "No insurance.  Hit / stand / double / split.\n";
    cout << "Hands alive: " << Hand::getObjCount()
         << "  Decks alive: " << Deck::getObjCount() << "\n";

    char again = 'y';
    while (again == 'y' || again == 'Y') {
        Player &player = table.getPlayer();
        Dealer &dealer = table.getDealer();
        Deck &deck = table.getDeck();

        if (!player.canPlay()) {
            cout << "\nOut of money. Thanks for playing.\n";
            break;
        }

        float bet = 0.0f;
        cout << "\n----------------------------\n";
        cout << "Bankroll: $" << player.getBankroll()
             << "  max bet $" << maximum(player.getBankroll(), 0.0f) << "\nBet: ";
        if (!readBet(bet)) {
            cout << "Enter a number for the bet.\n";
            continue;
        }
        try {
            player.checkBet(bet);
        } catch (Player::InvalidBet e) {
            cout << e.what() << endl;
            continue;
        }

        table.startRound(bet);
        table.dealOpening();

        dealer.showUpCard();
        cout << "You:    ";
        player.showHand(0);
        cout << "\n";

        Hand opening(player.getHand(0));
        cout << "Opening snapshot: " << opening
             << "  first card " << opening[0].face() << opening[0].suit() << "\n";

        bool playerBJ = (player.getHand(0).getNCards() == 2 &&
                         player.getHand(0).getValue() == 21);
        bool dealerBJ = dealer.hasBlackjack();

        if (playerBJ || dealerBJ) {
            dealer.showHand();
            settleHand(player, player.getHand(0), dealer.dealerHand(),
                       playerBJ, table.getConfig().getBjPay());
        } else {
            bool firstAction = true;
            bool handDone = false;

            while (!handDone) {
                cout << "Action [h/s/d";
                if (firstAction && player.canSplit(0)) cout << "/p";
                cout << "]: ";
                char choice = readChoice();

                if (choice == 'H') {
                    player.hit(0, deck.deal());
                    cout << "You: ";
                    player.showHand(0);
                    cout << "\n";
                    if (player.getHand(0).isBust()) {
                        cout << "Bust.\n";
                        handDone = true;
                    }
                } else if (choice == 'S') {
                    player.stand();
                    handDone = true;
                } else if (choice == 'D') {
                    if (player.doubleDown(0, deck.deal())) {
                        cout << "Double. You: ";
                        player.showHand(0);
                        cout << "\n";
                        handDone = true;
                    } else {
                        cout << "Need more cash to double.\n";
                    }
                } else if (choice == 'P' && firstAction && player.canSplit(0)) {
                    player.split(deck.deal(), deck.deal());
                    cout << "Split.\n";
                    for (int h = 0; h < player.getNHands(); h++) {
                        cout << "Hand " << (h + 1) << ": ";
                        player.showHand(h);
                        cout << "\n";
                        while (player.getHand(h).getValue() < 21) {
                            cout << "  [h/s]: ";
                            char ch2 = readChoice();
                            if (ch2 == 'S') break;
                            if (ch2 == 'H') {
                                player.hit(h, deck.deal());
                                cout << "  ";
                                player.showHand(h);
                                cout << "\n";
                            }
                        }
                    }
                    handDone = true;
                } else {
                    cout << "Use h, s, d, or p.\n";
                }
                firstAction = false;
            }

            bool anyAlive = false;
            for (int h = 0; h < player.getNHands(); h++) {
                if (!player.getHand(h).isBust()) anyAlive = true;
            }
            if (anyAlive) dealer.play(deck, table.getConfig().getHitSoft17());

            dealer.showHand();
            for (int h = 0; h < player.getNHands(); h++) {
                if (player.getHand(h) == dealer.dealerHand() &&
                    !player.getHand(h).isBust() &&
                    dealer.getValue() <= 21) {
                    cout << "  Totals match.\n";
                }
                settleHand(player, player.getHand(h), dealer.dealerHand(),
                           false, table.getConfig().getBjPay());
            }
        }

        AbsPlayer *seat[2];
        seat[0] = &player;
        seat[1] = &dealer;
        showSeats(seat, 2);

        cout << "Again (y/n)? ";
        cin >> again;
        if (!cin) {
            clearBadInput();
            again = 'n';
        }
    }

    PlayerRecord rec;
    rec.setRecord(table.getPlayer().getName(), table.getPlayer().getBankroll(),
                  table.getPlayer().getGames(), table.getPlayer().getWins(),
                  table.getPlayer().getLosses());
    recFile.clear();
    recFile.seekp(0, ios::end);
    rec.save(recFile);
    cout << "\nSaved session " << (nSaved + 1) << ": ";
    rec.display();
    cout << "Thanks for playing.\n";

    cfgFile.close();
    recFile.close();

    //Exit stage right!
    return 0;
}

void clearBadInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool readBet(float &bet) {
    if (!(cin >> bet)) {
        clearBadInput();
        return false;
    }
    return true;
}

char readChoice() {
    char choice;
    if (!(cin >> choice)) {
        clearBadInput();
        return '?';
    }
    return static_cast<char>(toupper(static_cast<unsigned char>(choice)));
}

void openSave(fstream &file, const char path[]) {
    file.open(path, ios::in | ios::out | ios::binary);
    if (!file) {
        file.clear();
        file.open(path, ios::in | ios::out | ios::binary | ios::trunc);
    }
    if (!file) throw PlayerRecord::FileError();
}

int loadHistory(fstream &file, vector<PlayerRecord> &history) {
    file.clear();
    file.seekg(0);
    PlayerRecord row;
    while (row.load(file)) {
        history.push_back(row);
    }
    file.clear();
    return static_cast<int>(history.size());
}

void showSeats(AbsPlayer *seat[], int nSeat) {
    cout << "Table seats:\n";
    for (int i = 0; i < nSeat; i++) {
        cout << "  " << seat[i]->getName()
             << " total " << seat[i]->getValue() << "  ";
        seat[i]->show();
    }
}

void settleHand(Player &player, const Hand &playerH, const Hand &dealerH,
                bool playerBJ, float bjPay) {
    int pv = playerH.getValue();
    int dv = dealerH.getValue();
    float bet = playerH.getWager();
    float floorBet = minimum(bet, player.getBankroll() + bet);

    player.recordGame();
    if (pv > 21) {
        cout << "  Bust — lose $" << floorBet << endl;
        player.recordLoss();
    } else if (dv > 21) {
        cout << "  Dealer bust — win $" << bet << endl;
        player.addMoney(bet * 2.0f);
        player.recordWin();
    } else if (playerBJ && dv != 21) {
        cout << "  Blackjack — win $" << (bet * bjPay) << endl;
        player.addMoney(bet + bet * bjPay);
        player.recordWin();
    } else if (pv > dv) {
        cout << "  You win $" << bet << endl;
        player.addMoney(bet * 2.0f);
        player.recordWin();
    } else if (pv < dv) {
        cout << "  Dealer wins — lose $" << bet << endl;
        player.recordLoss();
    } else {
        cout << "  Push — bet returned\n";
        player.addMoney(bet);
    }
}
