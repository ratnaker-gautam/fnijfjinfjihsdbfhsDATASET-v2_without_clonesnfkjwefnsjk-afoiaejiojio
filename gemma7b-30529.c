//Gemma-7B DATASET v1.0 Category: Poker Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52

void deal_cards(int *hand, int num_cards) {
  // Shuffle the cards
  srand(time(NULL));
  for (int i = 0; i < num_cards; i++) {
    hand[i] = rand() % NUM_CARDS;
  }
}

int main() {
  // Create a hand of cards
  int hand[5] = {0, 0, 0, 0, 0};

  // Deal the cards
  deal_cards(hand, 5);

  // Print the hand
  for (int i = 0; i < 5; i++) {
    switch (hand[i]) {
      case 0:
        printf("Ace ");
        break;
      case 1:
        printf("Two ");
        break;
      case 2:
        printf("Three ");
        break;
      case 3:
        printf("Four ");
        break;
      case 4:
        printf("Five ");
        break;
      case 5:
        printf("Six ");
        break;
      case 6:
        printf("Seven ");
        break;
      case 7:
        printf("Eight ");
        break;
      case 8:
        printf("Nine ");
        break;
      case 9:
        printf("Ten ");
        break;
      case 10:
        printf("Jack ");
        break;
      case 11:
        printf("Queen ");
        break;
      case 12:
        printf("King ");
        break;
    }
  }

  printf("\n");

  return 0;
}