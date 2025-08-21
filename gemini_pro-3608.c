//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// A structure to represent a card
typedef struct card {
  int suit;
  int rank;
} card;

// A function to compare two cards
int compare_cards(const void *a, const void *b) {
  const card *card1 = (const card *)a;
  const card *card2 = (const card *)b;

  if (card1->suit != card2->suit) {
    return card1->suit - card2->suit;
  } else {
    return card1->rank - card2->rank;
  }
}

// A function to print a card
void print_card(const card *card) {
  const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
  const char *ranks[] = {"Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace"};

  printf("%s of %s\n", ranks[card->rank], suits[card->suit]);
}

// A function to sort an array of cards
void sort_cards(card *cards, int num_cards) {
  qsort(cards, num_cards, sizeof(card), compare_cards);
}

// A function to print an array of cards
void print_cards(const card *cards, int num_cards) {
  for (int i = 0; i < num_cards; i++) {
    print_card(&cards[i]);
  }
}

// A function to generate a random deck of cards
void generate_deck(card *cards) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 13; j++) {
      cards[i * 13 + j].suit = i;
      cards[i * 13 + j].rank = j;
    }
  }
}

int main() {
  // Generate a random deck of cards
  card deck[52];
  generate_deck(deck);

  // Sort the deck of cards
  sort_cards(deck, 52);

  // Print the sorted deck of cards
  print_cards(deck, 52);

  return 0;
}