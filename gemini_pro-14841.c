//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

struct card {
  int suit;
  int rank;
};

struct deck {
  struct card cards[52];
  int num_cards;
};

void shuffle(struct deck *deck) {
  int i, j;
  struct card temp;
  for (i = 0; i < deck->num_cards; i++) {
    j = rand() % deck->num_cards;
    temp = deck->cards[i];
    deck->cards[i] = deck->cards[j];
    deck->cards[j] = temp;
  }
}

void deal(struct deck *deck, struct card *hand[], int num_hands) {
  int i, j;
  for (i = 0; i < num_hands; i++) {
    hand[i] = (struct card *)malloc(sizeof(struct card) * 5);
    for (j = 0; j < 5; j++) {
      hand[i][j] = deck->cards[i * 5 + j];
    }
  }
  deck->num_cards -= num_hands * 5;
}

void print_card(struct card *card) {
  char *suits[] = {"Clubs", "Diamonds", "Hearts", "Spades"};
  char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};
  printf("%s of %s\n", ranks[card->rank], suits[card->suit]);
}

void print_hand(struct card *hand[], int num_hands) {
  int i, j;
  for (i = 0; i < num_hands; i++) {
    printf("Hand %d:\n", i + 1);
    for (j = 0; j < 5; j++) {
      print_card(&hand[i][j]);
    }
    printf("\n");
  }
}

int main() {
  struct deck deck;
  struct card *hand[4];
  int i;
  // Initialize the deck
  for (i = 0; i < 52; i++) {
    deck.cards[i].suit = i / 13;
    deck.cards[i].rank = i % 13;
  }
  deck.num_cards = 52;
  // Shuffle the deck
  shuffle(&deck);
  // Deal the hands
  deal(&deck, hand, 4);
  // Print the hands
  print_hand(hand, 4);
  // Free the memory
  for (i = 0; i < 4; i++) {
    free(hand[i]);
  }
  return 0;
}