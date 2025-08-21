//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4
#define HAND_SIZE 5

// Card values
enum CardValue {
  TWO = 0,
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
};

// Card suits
enum CardSuit {
  CLUBS = 0,
  DIAMONDS,
  HEARTS,
  SPADES
};

// Card structure
struct Card {
  enum CardValue value;
  enum CardSuit suit;
};

// Hand structure
struct Hand {
  struct Card cards[HAND_SIZE];
};

// Deck structure
struct Deck {
  struct Card cards[NUM_CARDS];
};

// Player structure
struct Player {
  struct Hand hand;
  int chips;
};

// Function to initialize the deck
void initialize_deck(struct Deck *deck) {
  int i, j;
  for (i = 0; i < NUM_CARDS; i++) {
    deck->cards[i].value = i % 13;
    deck->cards[i].suit = i / 13;
  }
}

// Function to shuffle the deck
void shuffle_deck(struct Deck *deck) {
  int i, j;
  for (i = 0; i < NUM_CARDS; i++) {
    j = rand() % NUM_CARDS;
    struct Card temp = deck->cards[i];
    deck->cards[i] = deck->cards[j];
    deck->cards[j] = temp;
  }
}

// Function to deal cards to players
void deal_cards(struct Deck *deck, struct Player *players) {
  int i, j;
  for (i = 0; i < NUM_PLAYERS; i++) {
    for (j = 0; j < HAND_SIZE; j++) {
      players[i].hand.cards[j] = deck->cards[i * HAND_SIZE + j];
    }
  }
}

// Function to compare two hands
int compare_hands(struct Hand *hand1, struct Hand *hand2) {
  int i;
  for (i = 0; i < HAND_SIZE; i++) {
    if (hand1->cards[i].value > hand2->cards[i].value) {
      return 1;
    } else if (hand1->cards[i].value < hand2->cards[i].value) {
      return -1;
    }
  }
  return 0;
}

// Main function
int main() {
  // Initialize the deck
  struct Deck deck;
  initialize_deck(&deck);

  // Shuffle the deck
  shuffle_deck(&deck);

  // Create players
  struct Player players[NUM_PLAYERS];

  // Deal cards to players
  deal_cards(&deck, players);

  // Compare hands
  int i;
  for (i = 0; i < NUM_PLAYERS - 1; i++) {
    int result = compare_hands(&players[i].hand, &players[i + 1].hand);
    if (result > 0) {
      printf("Player %d wins!\n", i + 1);
    } else if (result < 0) {
      printf("Player %d wins!\n", i + 2);
    } else {
      printf("Tie!\n");
    }
  }

  return 0;
}