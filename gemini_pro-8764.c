//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4

// Card suits
#define CLUBS 0
#define DIAMONDS 1
#define HEARTS 2
#define SPADES 3

// Card ranks
#define TWO 0
#define THREE 1
#define FOUR 2
#define FIVE 3
#define SIX 4
#define SEVEN 5
#define EIGHT 6
#define NINE 7
#define TEN 8
#define JACK 9
#define QUEEN 10
#define KING 11
#define ACE 12

// Player hands
int hands[NUM_PLAYERS][NUM_CARDS];

// Deck of cards
int deck[NUM_CARDS];

// Function to initialize the deck of cards
void initialize_deck() {
  for (int i = 0; i < NUM_CARDS; i++) {
    deck[i] = i;
  }
}

// Function to shuffle the deck of cards
void shuffle_deck() {
  srand(time(NULL));
  for (int i = 0; i < NUM_CARDS; i++) {
    int r = rand() % NUM_CARDS;
    int temp = deck[i];
    deck[i] = deck[r];
    deck[r] = temp;
  }
}

// Function to deal cards to players
void deal_cards() {
  for (int i = 0; i < NUM_PLAYERS; i++) {
    for (int j = 0; j < NUM_CARDS; j++) {
      hands[i][j] = deck[j];
    }
  }
}

// Function to print a player's hand
void print_hand(int hand[]) {
  for (int i = 0; i < NUM_CARDS; i++) {
    int suit = hand[i] / 13;
    int rank = hand[i] % 13;
    char suit_char;
    char rank_char;
    switch (suit) {
      case CLUBS:
        suit_char = 'C';
        break;
      case DIAMONDS:
        suit_char = 'D';
        break;
      case HEARTS:
        suit_char = 'H';
        break;
      case SPADES:
        suit_char = 'S';
        break;
    }
    switch (rank) {
      case TWO:
        rank_char = '2';
        break;
      case THREE:
        rank_char = '3';
        break;
      case FOUR:
        rank_char = '4';
        break;
      case FIVE:
        rank_char = '5';
        break;
      case SIX:
        rank_char = '6';
        break;
      case SEVEN:
        rank_char = '7';
        break;
      case EIGHT:
        rank_char = '8';
        break;
      case NINE:
        rank_char = '9';
        break;
      case TEN:
        rank_char = 'T';
        break;
      case JACK:
        rank_char = 'J';
        break;
      case QUEEN:
        rank_char = 'Q';
        break;
      case KING:
        rank_char = 'K';
        break;
      case ACE:
        rank_char = 'A';
        break;
    }
    printf("%c%c ", suit_char, rank_char);
  }
  printf("\n");
}

// Main function
int main() {
  // Initialize the deck of cards
  initialize_deck();

  // Shuffle the deck of cards
  shuffle_deck();

  // Deal cards to players
  deal_cards();

  // Print each player's hand
  for (int i = 0; i < NUM_PLAYERS; i++) {
    printf("Player %d's hand: ", i + 1);
    print_hand(hands[i]);
  }

  return 0;
}