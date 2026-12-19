# Project 2 V3 — full checkoff map

Source: `Project2CheckOfSheet.pdf`. Fill Where and Line # from this map.

## Chapter 13 — Classes (32 pts)

| Section | Topic | Where | Lines |
|---|---|---|---|
| 13.1–3 | Instance of a Class | `main.cpp` creates `GameConfig`, `Table`, `Hand` | 54, 92, 139 |
| 13.4 | Private Data Members | class headers | Card.h 15; Deck.h 16–20; Hand.h 18–22; Player.h 19–26; GameConfig.h 16–19; PlayerRecord.h 17–21; Table.h 19–22 |
| 13.5 | Specification vs Implementation | each class `.h` + `.cpp` | Card, Deck, Hand, AbsPlayer, Player, Dealer, GameConfig, PlayerRecord, Table |
| 13.6 | Inline | getters in headers | Card.h 23; Deck.h 32–34; Hand.h 38–44; AbsPlayer.h 25–26; Player.h 62–67; Dealer.h 28; GameConfig.h 25–28; PlayerRecord.h 32–36; Table.h 27–34 |
| 13.7, 8, 10 | Constructors | default + parameterized | Card.h 18–19; Deck.h 23–24; Hand.h 25–26; Player.h 38–39; Dealer.h 17–18; GameConfig.h 22–23; Table.h 25–26 |
| 13.9 | Destructors | heap owners and virtual bases | Deck.cpp 44–48; Hand.cpp 42–46; AbsPlayer.cpp 16–17; Player.cpp 54–57; Dealer.cpp 18–19 |
| 13.12 | Arrays of Objects | shoe, seats, history | Deck.h `Card *card`; Player.h 20 `Hand *hands`; main.cpp 57 `vector<PlayerRecord>` |
| 13.16 | UML | `UML.md`, `doxygen/html/hierarchy.html`, `figures/uml_inheritance.png` | class diagram |

## Chapter 14 — More about Classes (26 pts)

| Section | Topic | Where | Lines |
|---|---|---|---|
| 14.1 | Static | `Hand`, `Deck`, `GameConfig` | Hand.h 22, 44; Deck.h 20, 34; GameConfig.h 19, 28; main.cpp 102–103 |
| 14.2 | Friends | `Hand` friend `operator<<` | Hand.h 51; Hand.cpp 138–144 |
| 14.4 | Copy Constructors | `Hand`, `Deck`, `Player` | Hand.h 27; Hand.cpp 31–40; Deck.cpp 33–42; Player.h 40; Player.cpp 46–52; main.cpp 139 |
| 14.5 | Operator Overloading | `[]`, `==`, `<<` | Hand.h 47, 49, 51; Hand.cpp 130–144; main.cpp 140–141, 216 |
| 14.7 | Aggregation | `Table` holds other objects | Table.h 19–22; Table.cpp 11–23; main.cpp 92 |

## Chapter 15 — Inheritance (24 pts)

| Section | Topic | Where | Lines |
|---|---|---|---|
| 15.1 | Protected members | `AbsPlayer` | AbsPlayer.h 17–19 |
| 15.2–5 | Base Class to Derived | `Player` from `AbsPlayer`, `Dealer` from `Player` | Player.h 17; Dealer.h 15; Player.cpp 13, 23; Dealer.cpp 12, 15 |
| 15.6 | Polymorphic associations | `AbsPlayer *` seats | main.cpp 226–229, 299–305; Player.h 59–60; Dealer.h 25–26 |
| 15.7 | Abstract Classes | `AbsPlayer` pure virtuals | AbsPlayer.h 27–28 |

## Chapter 16 — Advanced Classes (18 pts)

| Section | Topic | Where | Lines |
|---|---|---|---|
| 16.1 | Exceptions | nested exception classes, try/catch | Player.h 30–36; Player.cpp 85–91; PlayerRecord.h 24–27; main.cpp 59–64, 123–128; SimpleVector.h 28–30, 58 |
| 16.2–4 | Templates | function templates and class template | MinMax.h 12–21; SimpleVector.h 18–19; main.cpp 82–86, 119, 313 |
| 16.5 | STL | `vector<PlayerRecord>` history | main.cpp 57, 78, 288–296 |
