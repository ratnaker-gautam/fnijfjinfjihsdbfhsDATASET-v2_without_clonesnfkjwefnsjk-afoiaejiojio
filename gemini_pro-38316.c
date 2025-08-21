//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4

typedef struct {
  int rank;
  int suit;
} Card;

typedef struct {
  Card cards[5];
  int hand_rank;
} Hand;

// Prototypes
void shuffle_deck(Card *deck);
void deal_cards(Card *deck, Hand *hands);
void print_hand(Hand *hand);
int evaluate_hand(Hand *hand);

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create the deck of cards
  Card deck[NUM_CARDS];
  for (int i = 0; i < NUM_CARDS; i++) {
    deck[i].rank = i % 13 + 1;
    deck[i].suit = i / 13;
  }

  // Shuffle the deck
  shuffle_deck(deck);

  // Deal the cards
  Hand hands[NUM_PLAYERS];
  deal_cards(deck, hands);

  // Print the hands
  for (int i = 0; i < NUM_PLAYERS; i++) {
    printf("Player %d's hand:\n", i + 1);
    print_hand(&hands[i]);
  }

  // Evaluate the hands
  int winning_hand_index = -1;
  int winning_hand_rank = -1;
  for (int i = 0; i < NUM_PLAYERS; i++) {
    int hand_rank = evaluate_hand(&hands[i]);
    if (hand_rank > winning_hand_rank) {
      winning_hand_index = i;
      winning_hand_rank = hand_rank;
    }
  }

  // Print the winning hand
  printf("Player %d wins with a ", winning_hand_index + 1);
  switch (winning_hand_rank) {
    case 1:
      printf("high card\n");
      break;
    case 2:
      printf("pair\n");
      break;
    case 3:
      printf("two pair\n");
      break;
    case 4:
      printf("three of a kind\n");
      break;
    case 5:
      printf("straight\n");
      break;
    case 6:
      printf("flush\n");
      break;
    case 7:
      printf("full house\n");
      break;
    case 8:
      printf("four of a kind\n");
      break;
    case 9:
      printf("straight flush\n");
      break;
    case 10:
      printf("royal flush\n");
      break;
  }

  return 0;
}

void shuffle_deck(Card *deck) {
  for (int i = 0; i < NUM_CARDS; i++) {
    int j = rand() % NUM_CARDS;
    Card temp = deck[i];
    deck[i] = deck[j];
    deck[j] = temp;
  }
}

void deal_cards(Card *deck, Hand *hands) {
  for (int i = 0; i < NUM_PLAYERS; i++) {
    for (int j = 0; j < 5; j++) {
      hands[i].cards[j] = deck[i * 5 + j];
    }
  }
}

void print_hand(Hand *hand) {
  for (int i = 0; i < 5; i++) {
    printf("%d of ", hand->cards[i].rank);
    switch (hand->cards[i].suit) {
      case 0:
        printf("hearts\n");
        break;
      case 1:
        printf("diamonds\n");
        break;
      case 2:
        printf("clubs\n");
        break;
      case 3:
        printf("spades\n");
        break;
    }
  }
}

int evaluate_hand(Hand *hand) {
  // Sort the hand by rank
  for (int i = 0; i < 4; i++) {
    for (int j = i + 1; j < 5; j++) {
      if (hand->cards[j].rank < hand->cards[i].rank) {
        Card temp = hand->cards[i];
        hand->cards[i] = hand->cards[j];
        hand->cards[j] = temp;
      }
    }
  }

  // Check for a royal flush
  if (hand->cards[0].rank == 10 && hand->cards[1].rank == 11 && hand->cards[2].rank == 12 && hand->cards[3].rank == 13 && hand->cards[4].rank == 14 && hand->cards[0].suit == hand->cards[1].suit && hand->cards[1].suit == hand->cards[2].suit && hand->cards[2].suit == hand->cards[3].suit && hand->cards[3].suit == hand->cards[4].suit) {
    return 10;
  }

  // Check for a straight flush
  if (hand->cards[0].rank == hand->cards[1].rank - 1 && hand->cards[1].rank == hand->cards[2].rank - 1 && hand->cards[2].rank == hand->cards[3].rank - 1 && hand->cards[3].rank == hand->cards[4].rank - 1 && hand->cards[0].suit == hand->cards[1].suit && hand->cards[1].suit == hand->cards[2].suit && hand->cards[2].suit == hand->cards[3].suit && hand->cards[3].suit == hand->cards[4].suit) {
    return 9;
  }

  // Check for a four of a kind
  if (hand->cards[0].rank == hand->cards[1].rank && hand->cards[1].rank == hand->cards[2].rank && hand->cards[2].rank == hand->cards[3].rank) {
    return 8;
  }

  // Check for a full house
  if (hand->cards[0].rank == hand->cards[1].rank && hand->cards[1].rank == hand->cards[2].rank && hand->cards[3].rank == hand->cards[4].rank) {
    return 7;
  }

  // Check for a flush
  if (hand->cards[0].suit == hand->cards[1].suit && hand->cards[1].suit == hand->cards[2].suit && hand->cards[2].suit == hand->cards[3].suit && hand->cards[3].suit == hand->cards[4].suit) {
    return 6;
  }

  // Check for a straight
  if (hand->cards[0].rank == hand->cards[1].rank - 1 && hand->cards[1].rank == hand->cards[2].rank - 1 && hand->cards[2].rank == hand->cards[3].rank - 1 && hand->cards[3].rank == hand->cards[4].rank - 1) {
    return 5;
  }

  // Check for a three of a kind
  if (hand->cards[0].rank == hand->cards[1].rank && hand->cards[1].rank == hand->cards[2].rank) {
    return 4;
  }

  // Check for two pair
  if (hand->cards[0].rank == hand->cards[1].rank && hand->cards[2].rank == hand->cards[3].rank) {
    return 3;
  }

  // Check for a pair
  if (hand->cards[0].rank == hand->cards[1].rank) {
    return 2;
  }

  // High card
  return 1;
}