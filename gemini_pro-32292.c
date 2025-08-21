//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#define NUM_CARDS 5
#define NUM_PLAYERS 4
#define NUM_RANKS 13
#define NUM_SUITS 4

typedef enum {
  HEART,
  DIAMOND,
  CLUB,
  SPADE
} Suit;

typedef enum {
  TWO,
  THREE,
  FOUR,
  FIVE,
  SIX,
  SEVEN,
  EIGHT,
  NINE,
  TEN,
  JACK,
  QUEEN,
  KING,
  ACE
} Rank;

typedef struct {
  Rank rank;
  Suit suit;
} Card;

typedef struct {
  Card cards[NUM_CARDS];
} Hand;

typedef struct {
  Hand hands[NUM_PLAYERS];
} Table;

// Function prototypes
void shuffle_deck(Card deck[]);
void deal_cards(Table *table, Card deck[]);
void print_table(Table *table);
void evaluate_hands(Table *table);

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a deck of cards
  Card deck[NUM_RANKS * NUM_SUITS];
  for (int i = 0; i < NUM_RANKS; i++) {
    for (int j = 0; j < NUM_SUITS; j++) {
      deck[i * NUM_SUITS + j].rank = i;
      deck[i * NUM_SUITS + j].suit = j;
    }
  }

  // Shuffle the deck
  shuffle_deck(deck);

  // Create a table
  Table table;

  // Deal the cards
  deal_cards(&table, deck);

  // Print the table
  print_table(&table);

  // Evaluate the hands
  evaluate_hands(&table);

  return 0;
}

void shuffle_deck(Card deck[]) {
  for (int i = 0; i < NUM_RANKS * NUM_SUITS; i++) {
    int j = rand() % (NUM_RANKS * NUM_SUITS);
    Card temp = deck[i];
    deck[i] = deck[j];
    deck[j] = temp;
  }
}

void deal_cards(Table *table, Card deck[]) {
  for (int i = 0; i < NUM_PLAYERS; i++) {
    for (int j = 0; j < NUM_CARDS; j++) {
      table->hands[i].cards[j] = deck[i * NUM_CARDS + j];
    }
  }
}

void print_table(Table *table) {
  for (int i = 0; i < NUM_PLAYERS; i++) {
    printf("Player %d: ", i);
    for (int j = 0; j < NUM_CARDS; j++) {
      printf("%s of %s ",
             table->hands[i].cards[j].rank == ACE ? "Ace" :
             table->hands[i].cards[j].rank == KING ? "King" :
             table->hands[i].cards[j].rank == QUEEN ? "Queen" :
             table->hands[i].cards[j].rank == JACK ? "Jack" :
             table->hands[i].cards[j].rank == TEN ? "Ten" :
             table->hands[i].cards[j].rank == NINE ? "Nine" :
             table->hands[i].cards[j].rank == EIGHT ? "Eight" :
             table->hands[i].cards[j].rank == SEVEN ? "Seven" :
             table->hands[i].cards[j].rank == SIX ? "Six" :
             table->hands[i].cards[j].rank == FIVE ? "Five" :
             table->hands[i].cards[j].rank == FOUR ? "Four" :
             table->hands[i].cards[j].rank == THREE ? "Three" :
             table->hands[i].cards[j].rank == TWO ? "Two" : "Error",
             table->hands[i].cards[j].suit == HEART ? "Hearts" :
             table->hands[i].cards[j].suit == DIAMOND ? "Diamonds" :
             table->hands[i].cards[j].suit == CLUB ? "Clubs" :
             table->hands[i].cards[j].suit == SPADE ? "Spades" : "Error");
    }
    printf("\n");
  }
}

void evaluate_hands(Table *table) {
  for (int i = 0; i < NUM_PLAYERS; i++) {
    int flush = 1;
    int straight = 1;
    for (int j = 1; j < NUM_CARDS; j++) {
      if (table->hands[i].cards[j].suit != table->hands[i].cards[0].suit) {
        flush = 0;
      }
      if (table->hands[i].cards[j].rank != table->hands[i].cards[0].rank + j) {
        straight = 0;
      }
    }
    if (flush) {
      if (straight) {
        printf("Player %d has a straight flush!\n", i);
      } else {
        printf("Player %d has a flush!\n", i);
      }
    } else if (straight) {
      printf("Player %d has a straight!\n", i);
    } else {
      printf("Player %d has nothing.\n", i);
    }
  }
}