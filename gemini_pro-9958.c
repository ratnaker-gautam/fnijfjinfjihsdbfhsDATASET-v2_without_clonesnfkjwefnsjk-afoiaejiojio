//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 4
#define NUM_CARDS 52
#define NUM_RANKS 13
#define NUM_SUITS 4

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
    case 0:
      strcpy(rank_str, "A");
      break;
    case 10:
      strcpy(rank_str, "J");
      break;
    case 11:
      strcpy(rank_str, "Q");
      break;
    case 12:
      strcpy(rank_str, "K");
      break;
    default:
      sprintf(rank_str, "%d", card.rank + 1);
  }

  switch (card.suit) {
    case 0:
      strcpy(suit_str, "H");
      break;
    case 1:
      strcpy(suit_str, "D");
      break;
    case 2:
      strcpy(suit_str, "C");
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
    for (int j = 0; j < NUM_CARDS / NUM_PLAYERS; j++) {
      hands[i].cards[j] = deck->cards[i * (NUM_CARDS / NUM_PLAYERS) + j];
      hands[i].num_cards++;
      deck->num_cards--;
    }
  }
}

int compare_cards(Card card1, Card card2) {
  if (card1.rank > card2.rank) {
    return 1;
  } else if (card1.rank < card2.rank) {
    return -1;
  } else {
    return 0;
  }
}

int compare_hands(Hand *hands) {
  int winner = -1;
  int highest_rank = -1;

  for (int i = 0; i < NUM_PLAYERS; i++) {
    for (int j = 0; j < hands[i].num_cards; j++) {
      if (compare_cards(hands[i].cards[j], hands[winner].cards[j]) > 0) {
        winner = i;
        highest_rank = hands[i].cards[j].rank;
      }
    }
  }

  return winner;
}

int main() {
  srand(time(NULL));

  Deck deck;
  Hand hands[NUM_PLAYERS];

  for (int i = 0; i < NUM_RANKS; i++) {
    for (int j = 0; j < NUM_SUITS; j++) {
      deck.cards[i * NUM_SUITS + j].rank = i;
      deck.cards[i * NUM_SUITS + j].suit = j;
    }
  }

  deck.num_cards = NUM_CARDS;

  shuffle_deck(&deck);

  deal_cards(&deck, hands);

  print_deck(deck);

  for (int i = 0; i < NUM_PLAYERS; i++) {
    print_hand(hands[i]);
  }

  int winner = compare_hands(hands);

  printf("Player %d wins with a %s\n", winner + 1, hands[winner].cards[0].rank);

  return 0;
}