# Project 2 V1 — Chapter 13 checkoff map

Source: `Project/Project2CheckOfSheet.pdf`. Version 1 fills Chapter 13 only.

| Section | Topic | Where | Lines |
|---|---|---|---|
| 13.1–3 | Instance of a Class | `main.cpp` creates objects | 59–61, 57 |
| 13.4 | Private Data Members | `Card.h`, `Deck.h`, `Hand.h`, `Dealer.h`, `Player.h`, `GameConfig.h`, `PlayerRecord.h` | Card 14–15; Deck 14–18; Hand 14–18; Dealer 15–16; Player 17–26; GameConfig 15–18; PlayerRecord 15–20 |
| 13.5 | Specification vs Implementation | each class `.h` + `.cpp` | Card.h / Card.cpp, Deck.h / Deck.cpp, Hand.h / Hand.cpp, Dealer.h / Dealer.cpp, Player.h / Player.cpp, GameConfig.h / GameConfig.cpp, PlayerRecord.h / PlayerRecord.cpp |
| 13.6 | Inline | getters defined in headers | Card.h 23; Deck.h 28–29; Hand.h 32–34; Dealer.h 29; Player.h 48–55; GameConfig.h 24–26; PlayerRecord.h 26–30 |
| 13.7, 8, 10 | Constructors (overloading) | default + parameterized | Card.h 18–19, Card.cpp 11–17; Deck.h 21–22, Deck.cpp 13–27; Hand.h 21–22, Hand.cpp 12–24; Dealer.cpp 12–16; Player.cpp 14–38; GameConfig.cpp 12–20; PlayerRecord.cpp 13–23 |
| 13.9 | Destructors | heap owners | Deck.cpp 29–32; Hand.cpp 26–29; Dealer.cpp 18–20; Player.cpp 40–43 |
| 13.12 | Arrays of Objects | shoe, seats, save rows | Deck.h 18 `Card *card`; Player.h 21 `Hand *hands`; main.cpp 57 `PlayerRecord recs[1]` |
| 13.16 | UML | `UML.md` | class diagram |

Chapters 14–16 are left blank for later versions.
