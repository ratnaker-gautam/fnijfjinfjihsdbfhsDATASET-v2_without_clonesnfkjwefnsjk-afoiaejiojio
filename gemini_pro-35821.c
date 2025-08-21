//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum SUIT { HEARTS, DIAMONDS, CLUBS, SPADES };
enum RANK { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };
typedef struct {
  enum SUIT suit;
  enum RANK rank;
} Card;

typedef struct {
  Card *cards;
  int count;
  int capacity;
} Hand;

void init_deck(Card *deck) {
  int i = 0;
  for (enum SUIT suit = HEARTS; suit <= SPADES; suit++) {
    for (enum RANK rank = TWO; rank <= ACE; rank++) {
      deck[i].suit = suit;
      deck[i].rank = rank;
      i++;
    }
  }
}

void shuffle_deck(Card *deck, int count) {
  for (int i = 0; i < count; i++) {
    int j = rand() % count;
    Card temp = deck[i];
    deck[i] = deck[j];
    deck[j] = temp;
  }
}

void init_hand(Hand *hand, int capacity) {
  hand->cards = malloc(sizeof(Card) * capacity);
  hand->count = 0;
  hand->capacity = capacity;
}

void add_card_to_hand(Hand *hand, Card *card) {
  if (hand->count >= hand->capacity) {
    hand->capacity *= 2;
    hand->cards = realloc(hand->cards, sizeof(Card) * hand->capacity);
  }
  hand->cards[hand->count++] = *card;
}

void print_hand(Hand *hand) {
  for (int i = 0; i < hand->count; i++) {
    const char *suit_str[] = { "Hearts", "Diamonds", "Clubs", "Spades" };
    const char *rank_str[] = { "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace" };
    printf("%s of %s\n", rank_str[hand->cards[i].rank], suit_str[hand->cards[i].suit]);
  }
}

int evaluate_hand(Hand *hand) {
  int score = 0;
  int rank_counts[13] = { 0 };
  for (int i = 0; i < hand->count; i++) {
    rank_counts[hand->cards[i].rank]++;
  }

  // Check for pairs, three of a kind, four of a kind
  for (int i = 0; i < 13; i++) {
    if (rank_counts[i] == 2) {
      score += 1;
    } else if (rank_counts[i] == 3) {
      score += 3;
    } else if (rank_counts[i] == 4) {
      score += 4;
    }
  }

  // Check for flushes
  int suit_counts[4] = { 0 };
  for (int i = 0; i < hand->count; i++) {
    suit_counts[hand->cards[i].suit]++;
  }
  for (int i = 0; i < 4; i++) {
    if (suit_counts[i] == 5) {
      score += 5;
    }
  }

  // Check for straight
  int straight_count = 0;
  for (int i = 0; i < 13; i++) {
    if (rank_counts[i] > 0) {
      straight_count++;
    } else {
      straight_count = 0;
    }
  }
  if (straight_count >= 5) {
    score += 5;
  }

  // Check for full house
  int full_house = 0;
  for (int i = 0; i < 13; i++) {
    if (rank_counts[i] == 2) {
      for (int j = 0; j < 13; j++) {
        if (i == j) {
          continue;
        }
        if (rank_counts[j] == 3) {
          full_house = 1;
        }
      }
    }
  }
  if (full_house) {
    score += 6;
  }

  // Check for four of a kind and a pair
  int four_of_a_kind = 0;
  for (int i = 0; i < 13; i++) {
    if (rank_counts[i] == 4) {
      for (int j = 0; j < 13; j++) {
        if (i == j) {
          continue;
        }
        if (rank_counts[j] == 2) {
          four_of_a_kind = 1;
        }
      }
    }
  }
  if (four_of_a_kind) {
    score += 7;
  }

  // Check for straight flush
  int straight_flush = 0;
  int flush_count = 0;
  enum SUIT flush_suit = -1;
  for (int i = 0; i < 13; i++) {
    if (rank_counts[i] > 0) {
      if (flush_count == 0) {
        flush_suit = hand->cards[i].suit;
      } else if (flush_suit != hand->cards[i].suit) {
        flush_count = 0;
      }
      flush_count++;
    } else {
      flush_count = 0;
    }
  }
  if (flush_count >= 5) {
    if (straight_count >= 5) {
      straight_flush = 1;
    }
  }
  if (straight_flush) {
    score += 8;
  }

  // Check for royal flush
  int royal_flush = 0;
  if (straight_flush && rank_counts[8] > 0 && rank_counts[9] > 0 && rank_counts[10] > 0 && rank_counts[11] > 0 && rank_counts[12] > 0) {
    royal_flush = 1;
  }
  if (royal_flush) {
    score += 9;
  }

  return score;
}

int main() {
  srand(time(NULL));

  Card deck[52];
  init_deck(deck);
  shuffle_deck(deck, 52);

  Hand hand;
  init_hand(&hand, 5);
  add_card_to_hand(&hand, &deck[0]);
  add_card_to_hand(&hand, &deck[1]);
  add_card_to_hand(&hand, &deck[2]);
  add_card_to_hand(&hand, &deck[3]);
  add_card_to_hand(&hand, &deck[4]);

  print_hand(&hand);

  int score = evaluate_hand(&hand);
  printf("Score: %d\n", score);

  return 0;
}