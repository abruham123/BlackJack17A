# Project 2 V3 — main flowchart

Open `main_flowchart.drawio` in diagrams.net for the drawing.

```
start
  open config.bin and players.bin
  if a file cannot open: catch FileError, stop
  load saved rules and session history
  build Table from the last bankroll
  shuffle shoe
  while play again and bankroll > 0:
      read bet
      if letters: clear input, ask again
      if bet breaks the rule: catch InvalidBet, ask again
      deal four cards
      if natural blackjack: settle
      else: player acts, dealer draws to 17, settle
      show Player and Dealer through AbsPlayer pointers
  append this session to players.bin
  close files
end
```
