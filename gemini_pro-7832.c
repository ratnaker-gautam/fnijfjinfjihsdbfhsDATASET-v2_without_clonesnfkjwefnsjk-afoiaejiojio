//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52
#define MAX_NAME_LENGTH 20

typedef struct {
  char name[MAX_NAME_LENGTH];
  int score;
  int hand[MAX_CARDS];
  int handSize;
} Player;

typedef struct {
  int deck[MAX_CARDS];
  int deckSize;
} Deck;

void shuffleDeck(Deck *deck) {
  int i, j, k;
  for (i = 0; i < deck->deckSize; i++) {
    j = rand() % deck->deckSize;
    k = deck->deck[i];
    deck->deck[i] = deck->deck[j];
    deck->deck[j] = k;
  }
}

void dealCards(Deck *deck, Player *players, int numPlayers) {
  int i, j;
  for (i = 0; i < numPlayers; i++) {
    for (j = 0; j < 5; j++) {
      players[i].hand[j] = deck->deck[deck->deckSize - 1];
      deck->deckSize--;
      players[i].handSize++;
    }
  }
}

void printHand(Player *player) {
  int i;
  printf("%s's hand:\n", player->name);
  for (i = 0; i < player->handSize; i++) {
    printf("%d ", player->hand[i]);
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  Deck deck;
  int i;
  for (i = 0; i < MAX_CARDS; i++) {
    deck.deck[i] = i;
  }
  deck.deckSize = MAX_CARDS;

  Player players[MAX_PLAYERS];
  for (i = 0; i < MAX_PLAYERS; i++) {
    strcpy(players[i].name, "Player ");
    players[i].name[strlen(players[i].name)] = i + '0';
    players[i].score = 0;
    players[i].handSize = 0;
  }

  shuffleDeck(&deck);
  dealCards(&deck, players, MAX_PLAYERS);

  for (i = 0; i < MAX_PLAYERS; i++) {
    printHand(&players[i]);
  }

  return 0;
}