# Project 2 V2 — Chapter 13 and 14 checkoff map

Source: `Project/Project2CheckOfSheet.pdf`.

## Chapter 13 — Classes (32 pts)

| Section | Topic | Where | Lines |
|---|---|---|---|
| 13.1–3 | Instance of a Class | `main.cpp` creates `GameConfig`, `Table`, `Hand` snapshot | 45, 58, 97 |
| 13.4 | Private Data Members | class headers | Card.h 15; Deck.h 16–20; Hand.h 18–22; Dealer.h 16; Player.h 19–27; GameConfig.h 16–19; PlayerRecord.h 16–20; Table.h 19–22 |
| 13.5 | Specification vs Implementation | each class `.h` + `.cpp` | Card, Deck, Hand, Dealer, Player, GameConfig, PlayerRecord, Table |
| 13.6 | Inline | getters defined in headers | Card.h 23; Deck.h 32–34; Hand.h 38–44; Dealer.h 29; Player.h 53–60; GameConfig.h 25–28; PlayerRecord.h 26–30; Table.h 27–34 |
| 13.7, 8, 10 | Constructors (overloading) | default + parameterized | Card.h 18–19; Deck.h 23–24; Hand.h 25–26; Dealer.h 19–20; Player.h 32–33; GameConfig.h 22–23; PlayerRecord.h 23–24; Table.h 25–26 |
| 13.9 | Destructors | heap owners | Deck.cpp 44–48; Hand.cpp 42–46; Dealer.cpp 18–20; Player.cpp 60–63 |
| 13.12 | Arrays of Objects | shoe, seats, save rows | Deck.h 19 `Card *card`; Player.h 22 `Hand *hands`; main.cpp 57 `PlayerRecord recs[1]` |
| 13.16 | UML | `UML.md` | class diagram |

## Chapter 14 — More about Classes (26 pts)

| Section | Topic | Where | Lines | Notes |
|---|---|---|---|---|
| 14.1 | Static | `Hand`, `Deck`, `GameConfig` | Hand.h 22, 44; Hand.cpp 13, 20, 28, 39, 45; Deck.h 20, 34; Deck.cpp 13, 21, 30, 41, 47; GameConfig.h 19, 28; GameConfig.cpp 12; main.cpp 45, 64–65 | object counts and shared 3:2 pay |
| 14.2 | Friends | `Hand` friend `operator<<` | Hand.h 51; Hand.cpp 138–144; Player.cpp 169; Dealer.cpp 51; main.cpp 98 | prints without public cards |
| 14.4 | Copy Constructors | `Hand`, `Deck`, `Player` | Hand.h 27; Hand.cpp 31–40; Deck.h 25; Deck.cpp 33–42; Player.h 34; Player.cpp 40–58; main.cpp 97 | deep copy of heap arrays |
| 14.5 | Operator Overloading | three operators on `Hand` | Hand.h 47, 49, 51; Hand.cpp 130–144; main.cpp 98–99, 175 | `[]`, `==`, `<<` |
| 14.7 | Aggregation | `Table` holds other objects | Table.h 19–22; Table.cpp 11–23; main.cpp 58, 69–71 | config, deck, dealer, player can exist alone |

Chapters 15–16 are left blank for later versions.
