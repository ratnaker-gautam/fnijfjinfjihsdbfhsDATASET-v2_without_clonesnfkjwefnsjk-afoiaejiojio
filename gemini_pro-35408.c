//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>

typedef struct {
  int value;
  char suit;
} Card;

typedef struct {
  Card* cards;
  int size;
} Hand;

int compare(const void* a, const void* b) {
  Card* ca = (Card*)a;
  Card* cb = (Card*)b;
  return ca->value - cb->value;
}

int main() {
  // Initialize the deck
  Card deck[52];
  for (int i = 0; i < 52; i++) {
    deck[i].value = (i % 13) + 1;
    deck[i].suit = "SHCD"[i / 13];
  }

  // Shuffle the deck
  for (int i = 0; i < 52; i++) {
    int j = rand() % 52;
    Card tmp = deck[i];
    deck[i] = deck[j];
    deck[j] = tmp;
  }

  // Deal the hands
  Hand hands[4];
  for (int i = 0; i < 4; i++) {
    hands[i].cards = malloc(sizeof(Card) * 5);
    hands[i].size = 5;
    for (int j = 0; j < 5; j++) {
      hands[i].cards[j] = deck[i * 5 + j];
    }
  }

  // Sort the hands
  for (int i = 0; i < 4; i++) {
    qsort(hands[i].cards, hands[i].size, sizeof(Card), compare);
  }

  // Evaluate the hands
  int best_hand = -1;
  int best_score = -1;
  for (int i = 0; i < 4; i++) {
    int score = 0;
    // Check for a royal flush
    if (hands[i].cards[0].value == 10 &&
        hands[i].cards[1].value == 11 &&
        hands[i].cards[2].value == 12 &&
        hands[i].cards[3].value == 13 &&
        hands[i].cards[4].value == 14 &&
        hands[i].cards[0].suit == hands[i].cards[1].suit &&
        hands[i].cards[1].suit == hands[i].cards[2].suit &&
        hands[i].cards[2].suit == hands[i].cards[3].suit &&
        hands[i].cards[3].suit == hands[i].cards[4].suit) {
      score = 10;
    }
    // Check for a straight flush
    else if (hands[i].cards[0].value + 1 == hands[i].cards[1].value &&
             hands[i].cards[1].value + 1 == hands[i].cards[2].value &&
             hands[i].cards[2].value + 1 == hands[i].cards[3].value &&
             hands[i].cards[3].value + 1 == hands[i].cards[4].value &&
             hands[i].cards[0].suit == hands[i].cards[1].suit &&
             hands[i].cards[1].suit == hands[i].cards[2].suit &&
             hands[i].cards[2].suit == hands[i].cards[3].suit &&
             hands[i].cards[3].suit == hands[i].cards[4].suit) {
      score = 9;
    }
    // Check for a four of a kind
    else if (hands[i].cards[0].value == hands[i].cards[1].value &&
             hands[i].cards[1].value == hands[i].cards[2].value &&
             hands[i].cards[2].value == hands[i].cards[3].value) {
      score = 8;
    }
    // Check for a full house
    else if (hands[i].cards[0].value == hands[i].cards[1].value &&
             hands[i].cards[1].value != hands[i].cards[2].value &&
             hands[i].cards[2].value == hands[i].cards[3].value &&
             hands[i].cards[3].value == hands[i].cards[4].value) {
      score = 7;
    }
    // Check for a flush
    else if (hands[i].cards[0].suit == hands[i].cards[1].suit &&
             hands[i].cards[1].suit == hands[i].cards[2].suit &&
             hands[i].cards[2].suit == hands[i].cards[3].suit &&
             hands[i].cards[3].suit == hands[i].cards[4].suit) {
      score = 6;
    }
    // Check for a straight
    else if (hands[i].cards[0].value + 1 == hands[i].cards[1].value &&
             hands[i].cards[1].value + 1 == hands[i].cards[2].value &&
             hands[i].cards[2].value + 1 == hands[i].cards[3].value &&
             hands[i].cards[3].value + 1 == hands[i].cards[4].value) {
      score = 5;
    }
    // Check for a three of a kind
    else if (hands[i].cards[0].value == hands[i].cards[1].value &&
             hands[i].cards[1].value == hands[i].cards[2].value) {
      score = 4;
    }
    // Check for two pair
    else if (hands[i].cards[0].value == hands[i].cards[1].value &&
             hands[i].cards[2].value == hands[i].cards[3].value) {
      score = 3;
    }
    // Check for a pair
    else if (hands[i].cards[0].value == hands[i].cards[1].value) {
      score = 2;
    }
    // Check for a high card
    else {
      score = 1;
    }

    // Update the best hand if this hand is better
    if (score > best_score) {
      best_hand = i;
      best_score = score;
    }
  }

  // Print the winning hand
  printf("The winning hand is: ");
  for (int i = 0; i < 5; i++) {
    printf("%d%c ", hands[best_hand].cards[i].value, hands[best_hand].cards[i].suit);
  }
  printf("\n");

  // Free the memory
  for (int i = 0; i < 4; i++) {
    free(hands[i].cards);
  }

  return 0;
}