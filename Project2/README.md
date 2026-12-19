# Blackjack — Project 2 Version 3

Final CSC/CIS 17A Project 2 build for Abraham Murillo. Chapters 13–16.

Project 1 stays in `Project/`. Version 1 is the Chapter 13 class rebuild. Version 2 added Chapter 14. This folder is the submission version.

GitHub: https://github.com/abruham123/BlackJack17A

## What Version 3 covers

- Chapter 13 classes, private data, `.h`/`.cpp` split, constructors, destructors, arrays of objects
- Chapter 14 static members, friend `<<`, copy constructors, operators `[]` `==` `<<`, `Table` aggregation
- Chapter 15 protected members, `AbsPlayer` abstract base, `Player` derived, `Dealer` derived from `Player`, polymorphic `AbsPlayer *` seats
- Chapter 16 nested exceptions, `MinMax` function templates, `SimpleVector` class template, `vector` save history

Rules stay the same: hit / stand / double / split, dealer stands on 17, blackjack pays 3:2, no insurance.

## Rubric fixes carried forward from Project 1

- Letter bets no longer loop forever. Bad input is cleared and the player is asked again.
- `players.bin` keeps more than one session. The next run loads those records and continues from the last bankroll.
- `main_flowchart.drawio` is the draw.io source for the `main` flowchart.
- `PSEUDOCODE.md` and `DEVELOPMENT.md` record the procedure and the three versions.

## Build and run

```bash
cd Project2
make
./blackjack
```

## Planned tag

`project2-v3.0.0` after this version is frozen.

## Docs in this folder

- `CHECKOFF.md` — all 100 checkoff points
- `UML.md` — class diagram
- `FLOWCHART.md` — text flow of `main`
- `main_flowchart.drawio` — draw.io source
- `PSEUDOCODE.md`
- `DEVELOPMENT.md`
- `GITHUB_LINK.txt`
- `Project2WriteUp.pdf` — formal write-up with figures
- `screenshots/` — annotated gameplay screenshots
- `figures/` — UML and call-graph images from the Doxygen run
- `doxygen/html/index.html` — generated Doxygen site, including UML and call graphs
- `Doxyfile` — settings used to generate that HTML

Open the Doxygen site in a browser:

```bash
open doxygen/html/index.html
```

To zip for Canvas, put the cleaned `Project2` contents in a parent folder named `Project_2`, including the Doxygen HTML and `GITHUB_LINK.txt`.
