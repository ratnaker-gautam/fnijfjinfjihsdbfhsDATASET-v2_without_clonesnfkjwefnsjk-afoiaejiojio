//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_RANKS 13
#define NUM_SUITS 4
#define NUM_CARDS 52
#define NUM_PLAYERS 4

typedef struct {
  int rank;
  int suit;
} Card;

typedef struct {
  Card cards[NUM_CARDS];
  int num_cards;
} Deck;

typedef struct {
  Card cards[NUM_CARDS];
  int num_cards;
} Hand;

void print_card(Card card) {
  char rank_str[3];
  char suit_str[2];

  switch (card.rank) {
    case 10:
      strcpy(rank_str, "J");
      break;
    case 11:
      strcpy(rank_str, "Q");
      break;
    case 12:
      strcpy(rank_str, "K");
      break;
    case 13:
      strcpy(rank_str, "A");
      break;
    default:
      sprintf(rank_str, "%d", card.rank);
      break;
  }

  switch (card.suit) {
    case 0:
      strcpy(suit_str, "C");
      break;
    case 1:
      strcpy(suit_str, "D");
      break;
    case 2:
      strcpy(suit_str, "H");
      break;
    case 3:
      strcpy(suit_str, "S");
      break;
  }

  printf("%s%s ", rank_str, suit_str);
}

void print_deck(Deck deck) {
  for (int i = 0; i < deck.num_cards; i++) {
    print_card(deck.cards[i]);
  }
  printf("\n");
}

void print_hand(Hand hand) {
  for (int i = 0; i < hand.num_cards; i++) {
    print_card(hand.cards[i]);
  }
  printf("\n");
}

void shuffle_deck(Deck *deck) {
  for (int i = 0; i < deck->num_cards; i++) {
    int j = rand() % deck->num_cards;
    Card temp = deck->cards[i];
    deck->cards[i] = deck->cards[j];
    deck->cards[j] = temp;
  }
}

void deal_cards(Deck *deck, Hand *hands) {
  for (int i = 0; i < NUM_PLAYERS; i++) {
    for (int j = 0; j < NUM_CARDS; j++) {
      hands[i].cards[j] = deck->cards[j];
      deck->num_cards--;
      hands[i].num_cards++;
    }
  }
}

int compare_hands(Hand hand1, Hand hand2) {
  // Compare the hands based on their ranks.
  for (int i = 0; i < NUM_CARDS; i++) {
    if (hand1.cards[i].rank > hand2.cards[i].rank) {
      return 1;
    } else if (hand1.cards[i].rank < hand2.cards[i].rank) {
      return -1;
    }
  }

  // If the hands have the same rank, compare the hands based on their suits.
  for (int i = 0; i < NUM_CARDS; i++) {
    if (hand1.cards[i].suit > hand2.cards[i].suit) {
      return 1;
    } else if (hand1.cards[i].suit < hand2.cards[i].suit) {
      return -1;
    }
  }

  // If the hands have the same rank and suit, then they are equal.
  return 0;
}

int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Create a deck of cards.
  Deck deck;
  for (int i = 0; i < NUM_RANKS; i++) {
    for (int j = 0; j < NUM_SUITS; j++) {
      deck.cards[i * NUM_SUITS + j].rank = i + 1;
      deck.cards[i * NUM_SUITS + j].suit = j;
    }
  }
  deck.num_cards = NUM_CARDS;

  // Shuffle the deck.
  shuffle_deck(&deck);

  // Deal the cards to the players.
  Hand hands[NUM_PLAYERS];
  deal_cards(&deck, hands);

  // Print the hands.
  for (int i = 0; i < NUM_PLAYERS; i++) {
    printf("Player %d's hand: ", i + 1);
    print_hand(hands[i]);
  }

  // Compare the hands.
  int winner = -1;
  for (int i = 0; i < NUM_PLAYERS; i++) {
    for (int j = i + 1; j < NUM_PLAYERS; j++) {
      int result = compare_hands(hands[i], hands[j]);
      if (result > 0) {
        winner = i;
      } else if (result < 0) {
        winner = j;
      }
    }
  }

  // Print the winner.
  if (winner == -1) {
    printf("Tie!\n");
  } else {
    printf("Player %d wins!\n", winner + 1);
  }

  return 0;
}