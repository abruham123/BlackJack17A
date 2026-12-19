# Project 2 Version 3 — Chapters 13-16
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
OBJS = main.o Card.o Deck.o Hand.o AbsPlayer.o Dealer.o Player.o GameConfig.o PlayerRecord.o Table.o

blackjack: $(OBJS)
	$(CXX) $(CXXFLAGS) -o blackjack $(OBJS)

main.o: main.cpp Card.h Deck.h Hand.h AbsPlayer.h Dealer.h Player.h GameConfig.h PlayerRecord.h Table.h MinMax.h SimpleVector.h
Card.o: Card.cpp Card.h
Deck.o: Deck.cpp Deck.h Card.h
Hand.o: Hand.cpp Hand.h Card.h
AbsPlayer.o: AbsPlayer.cpp AbsPlayer.h
Dealer.o: Dealer.cpp Dealer.h Player.h Deck.h
Player.o: Player.cpp Player.h AbsPlayer.h Hand.h
GameConfig.o: GameConfig.cpp GameConfig.h
PlayerRecord.o: PlayerRecord.cpp PlayerRecord.h
Table.o: Table.cpp Table.h GameConfig.h Deck.h Dealer.h Player.h

clean:
	rm -f $(OBJS) blackjack
