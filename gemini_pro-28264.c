//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {RANK_COUNT = 13, SUIT_COUNT = 4, HAND_SIZE = 5};

typedef enum {
  RANK_2,
  RANK_3,
  RANK_4,
  RANK_5,
  RANK_6,
  RANK_7,
  RANK_8,
  RANK_9,
  RANK_10,
  RANK_JACK,
  RANK_QUEEN,
  RANK_KING,
  RANK_ACE
} rank_t;

typedef enum {
  SUIT_CLUBS,
  SUIT_DIAMONDS,
  SUIT_HEARTS,
  SUIT_SPADES
} suit_t;

typedef struct {
  rank_t rank;
  suit_t suit;
} card_t;

typedef struct {
  card_t cards[HAND_SIZE];
} hand_t;

void print_card(card_t card) {
  char rank_chars[] = "23456789TJQKA";
  char suit_chars[] = "CDUHS";
  printf("%c%c", rank_chars[card.rank], suit_chars[card.suit]);
}

void print_hand(hand_t hand) {
  for (int i = 0; i < HAND_SIZE; i++) {
    print_card(hand.cards[i]);
    printf(" ");
  }
  printf("\n");
}

int compare_cards(card_t card1, card_t card2) {
  if (card1.rank > card2.rank) {
    return 1;
  } else if (card1.rank < card2.rank) {
    return -1;
  } else {
    return 0;
  }
}

void sort_hand(hand_t *hand) {
  qsort(hand->cards, HAND_SIZE, sizeof(card_t), (int (*)(const void *, const void *))compare_cards);
}

int main() {
  hand_t hand;
  srand(time(NULL));

  // Generate a random hand of cards
  for (int i = 0; i < HAND_SIZE; i++) {
    hand.cards[i].rank = rand() % RANK_COUNT;
    hand.cards[i].suit = rand() % SUIT_COUNT;
  }

  // Sort the hand in ascending order
  sort_hand(&hand);

  // Print the hand
  printf("Your hand: ");
  print_hand(hand);

  // Check for a pair
  int pair_count = 0;
  for (int i = 0; i < HAND_SIZE - 1; i++) {
    if (hand.cards[i].rank == hand.cards[i + 1].rank) {
      pair_count++;
    }
  }

  // Print the result
  if (pair_count == 1) {
    printf("You have a pair.\n");
  } else {
    printf("You do not have a pair.\n");
  }

  return 0;
}