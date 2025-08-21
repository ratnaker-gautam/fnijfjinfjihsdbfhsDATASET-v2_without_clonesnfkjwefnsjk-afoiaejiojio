//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 5
#define NUM_SUITS 4
#define NUM_RANKS 13

typedef struct card {
  int suit;
  int rank;
} card;

typedef struct hand {
  card cards[NUM_CARDS];
} hand;

void print_card(card c) {
  char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
  char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};
  printf("%s of %s\n", ranks[c.rank], suits[c.suit]);
}

void print_hand(hand h) {
  for (int i = 0; i < NUM_CARDS; i++) {
    print_card(h.cards[i]);
  }
}

int compare_cards(card a, card b) {
  if (a.rank > b.rank) {
    return 1;
  } else if (a.rank < b.rank) {
    return -1;
  } else {
    return 0;
  }
}

int compare_hands(hand a, hand b) {
  for (int i = 0; i < NUM_CARDS; i++) {
    int result = compare_cards(a.cards[i], b.cards[i]);
    if (result != 0) {
      return result;
    }
  }
  return 0;
}

int main() {
  srand(time(NULL));

  hand h1, h2;

  for (int i = 0; i < NUM_CARDS; i++) {
    h1.cards[i].suit = rand() % NUM_SUITS;
    h1.cards[i].rank = rand() % NUM_RANKS;
    h2.cards[i].suit = rand() % NUM_SUITS;
    h2.cards[i].rank = rand() % NUM_RANKS;
  }

  printf("Hand 1:\n");
  print_hand(h1);

  printf("Hand 2:\n");
  print_hand(h2);

  int result = compare_hands(h1, h2);

  if (result == 1) {
    printf("Hand 1 wins!\n");
  } else if (result == -1) {
    printf("Hand 2 wins!\n");
  } else {
    printf("Tie!\n");
  }

  return 0;
}