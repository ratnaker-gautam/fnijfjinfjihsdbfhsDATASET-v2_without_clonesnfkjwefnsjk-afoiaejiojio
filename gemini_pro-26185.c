//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

typedef struct card {
  int suit;
  int rank;
} card;

typedef struct hand {
  card cards[HAND_SIZE];
} hand;

typedef struct game {
  card deck[DECK_SIZE];
  hand hands[4];
  int current_player;
} game;

void shuffle(card *deck) {
  for (int i = 0; i < DECK_SIZE; i++) {
    int j = rand() % DECK_SIZE;
    card temp = deck[i];
    deck[i] = deck[j];
    deck[j] = temp;
  }
}

void deal(game *g) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < HAND_SIZE; j++) {
      g->hands[i].cards[j] = g->deck[i * HAND_SIZE + j];
    }
  }
}

void print_hand(hand *h) {
  for (int i = 0; i < HAND_SIZE; i++) {
    printf("%s of %s\n", h->cards[i].rank, h->cards[i].suit);
  }
}

int main() {
  game g;

  // Seed the random number generator
  srand(time(NULL));

  // Create the deck of cards
  for (int i = 0; i < DECK_SIZE; i++) {
    g.deck[i].suit = i / 13;
    g.deck[i].rank = i % 13;
  }

  // Shuffle the deck
  shuffle(g.deck);

  // Deal the cards
  deal(&g);

  // Print the hands
  for (int i = 0; i < 4; i++) {
    printf("Hand %d:\n", i + 1);
    print_hand(&g.hands[i]);
    printf("\n");
  }

  return 0;
}