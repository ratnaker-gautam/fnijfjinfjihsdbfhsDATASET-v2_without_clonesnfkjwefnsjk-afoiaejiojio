//Code Llama-13B DATASET v1.0 Category: Poker Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 5
#define NUM_HANDS 5
#define NUM_CARDS 52

typedef struct {
  int rank;
  char suit;
} Card;

typedef struct {
  Card cards[NUM_CARDS];
  int num_cards;
} Deck;

typedef struct {
  Card hand[NUM_HANDS];
  int num_hands;
} Player;

void init_deck(Deck *deck) {
  int i, j;
  for (i = 0; i < NUM_CARDS; i++) {
    deck->cards[i].rank = i % 13;
    deck->cards[i].suit = i / 13;
  }
  deck->num_cards = NUM_CARDS;
}

void shuffle_deck(Deck *deck) {
  int i, j;
  for (i = 0; i < NUM_CARDS; i++) {
    j = rand() % NUM_CARDS;
    Card temp = deck->cards[i];
    deck->cards[i] = deck->cards[j];
    deck->cards[j] = temp;
  }
}

void deal_cards(Deck *deck, Player *players) {
  int i, j;
  for (i = 0; i < NUM_PLAYERS; i++) {
    players[i].num_hands = 0;
  }
  for (i = 0; i < NUM_CARDS; i++) {
    j = rand() % NUM_PLAYERS;
    players[j].hand[players[j].num_hands] = deck->cards[i];
    players[j].num_hands++;
  }
}

void print_hand(Card *hand, int num_hands) {
  int i;
  for (i = 0; i < num_hands; i++) {
    printf("%i of %c\n", hand[i].rank, hand[i].suit);
  }
}

void print_deck(Deck *deck) {
  int i;
  for (i = 0; i < deck->num_cards; i++) {
    printf("%i of %c\n", deck->cards[i].rank, deck->cards[i].suit);
  }
}

int main() {
  srand(time(NULL));
  Deck deck;
  Player players[NUM_PLAYERS];
  init_deck(&deck);
  shuffle_deck(&deck);
  deal_cards(&deck, players);
  print_deck(&deck);
  print_hand(players[0].hand, players[0].num_hands);
  return 0;
}