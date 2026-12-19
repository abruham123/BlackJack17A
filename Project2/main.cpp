/* 
 * File:   main.cpp
 * Author: Abraham Murillo
 * Created on December 18, 2026
 * Purpose: Project 2 Version 2 — Chapter 14 on top of the V1 classes.
 *          Adds static members, a friend <<, copy constructors,
 *          operators [] and ==, and a Table that aggregates the game.
 *          Rules stay the same as Project 1 / V1.
 */

//System Libraries
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <fstream>
using namespace std;

//User Libraries
#include "Card.h"
#include "Deck.h"
#include "Hand.h"
#include "Dealer.h"
#include "Player.h"
#include "GameConfig.h"
#include "PlayerRecord.h"
#include "Table.h"

//Global Constants Only, No Global Variables
const bool  HIT_SOFT_17 = false;
const int   MAX_CARDS   = 12;
const int   MAX_HANDS   = 4;

//Function Prototypes
void settleHand(Player &player, const Hand &playerH, const Hand &dealerH,
                bool playerBJ, float bjPay);
char readChoice();

//Execution Begins Here
int main(int, char**) {
    srand(static_cast<unsigned int>(time(0)));
    cout << fixed << setprecision(2);

    GameConfig cfg(1, HIT_SOFT_17, GameConfig::getDefaultBjPay());

    fstream cfgFile;
    fstream recFile;
    cfgFile.open("config.bin", ios::in | ios::out | ios::binary | ios::trunc);
    recFile.open("players.bin", ios::in | ios::out | ios::binary | ios::trunc);
    if (!cfgFile || !recFile) {
        cout << "Could not open save files.\n";
        return 1;
    }
    cfg.save(cfgFile);

    PlayerRecord recs[1];
    Table table(cfg, MAX_HANDS, MAX_CARDS, 100.0f);
    table.getDeck().shuffle();

    cout << "\n===== BLACKJACK Project 2 v2 =====\n";
    cout << "Bankroll starts at $100.  No insurance.\n";
    cout << "[h] hit  [s] stand  [d] double  [p] split\n";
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
        cout << "Bankroll: $" << player.getBankroll() << "\nBet: ";
        cin >> bet;
        if (bet <= 0.0f || bet > player.getBankroll()) {
            cout << "Invalid bet.\nAgain (y/n)? ";
            cin >> again;
            continue;
        }

        table.startRound(bet);
        table.dealOpening();

        dealer.showUpCard();
        cout << "You:    ";
        player.showHand(0);
        cout << "\n";

        // Copy constructor: snapshot of the opening hand
        Hand opening(player.getHand(0));
        cout << "Opening snapshot: " << opening
             << "  first card " << opening[0].face() << opening[0].suit() << "\n";

        bool playerBJ = (player.getHand(0).getNCards() == 2 &&
                         player.getHand(0).getValue() == 21);
        bool dealerBJ = dealer.hasBlackjack();

        if (playerBJ || dealerBJ) {
            dealer.showHand();
            settleHand(player, player.getHand(0), dealer.getHand(),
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
                } else if (isalpha(static_cast<unsigned char>(choice))) {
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
                // operator== : same blackjack total is a push candidate
                if (player.getHand(h) == dealer.getHand() &&
                    !player.getHand(h).isBust() &&
                    dealer.getValue() <= 21) {
                    cout << "  Totals match.\n";
                }
                settleHand(player, player.getHand(h), dealer.getHand(),
                           false, table.getConfig().getBjPay());
            }
        }

        player.show();
        cout << "Again (y/n)? ";
        cin >> again;
    }

    recs[0].setRecord(table.getPlayer().getName(), table.getPlayer().getBankroll(),
                      table.getPlayer().getGames(), table.getPlayer().getWins(),
                      table.getPlayer().getLosses());
    recs[0].save(recFile);
    cout << "\nSaved: ";
    recs[0].display();
    cout << "Thanks for playing.\n";

    cfgFile.close();
    recFile.close();

    //Exit stage right!
    return 0;
}

char readChoice() {
    char choice;
    cin >> choice;
    return static_cast<char>(toupper(static_cast<unsigned char>(choice)));
}

void settleHand(Player &player, const Hand &playerH, const Hand &dealerH,
                bool playerBJ, float bjPay) {
    int pv = playerH.getValue();
    int dv = dealerH.getValue();
    float bet = playerH.getWager();

    player.recordGame();
    if (pv > 21) {
        cout << "  Bust — lose $" << bet << endl;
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
