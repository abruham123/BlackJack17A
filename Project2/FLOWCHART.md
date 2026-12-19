# Project 2 V1 — main flowchart

```
start
  seed rand, money format
  open config.bin and players.bin
  save GameConfig
  create Deck, Dealer, Player
  shuffle shoe
  while play again:
      if bankroll <= 0: stop
      read bet
      if bet invalid: ask again
      clear Dealer and Player hands
      take bet from bankroll
      deal player, dealer, player, dealer
      show dealer up-card and player hand
      if natural blackjack:
          reveal dealer, settle
      else:
          player acts: hit / stand / double / split
          if any hand still alive: dealer draws to 17
          settle each player hand
      print bankroll and W/L
  save PlayerRecord
  close files
end
```
