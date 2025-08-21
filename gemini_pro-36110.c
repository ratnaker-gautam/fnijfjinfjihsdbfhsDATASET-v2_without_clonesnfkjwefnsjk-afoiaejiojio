//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52
#define MIN_CARDS_TO_WIN 3

typedef struct {
  int rank;
  char suit;
} Card;

typedef struct {
  Card cards[MAX_CARDS];
  int num_cards;
} Hand;

typedef struct {
  int player_num;
  Hand hand;
} Player;

void print_card(Card card) {
  char rank_str[] = "23456789TJQKA";
  char suit_str[] = "SHDC";
  printf("%c%c", rank_str[card.rank - 2], suit_str[card.suit - 1]);
}

void print_hand(Hand hand) {
  for (int i = 0; i < hand.num_cards; i++) {
    print_card(hand.cards[i]);
    printf(" ");
  }
  printf("\n");
}

void shuffle_deck(Card deck[]) {
  for (int i = 0; i < MAX_CARDS; i++) {
    int j = rand() % MAX_CARDS;
    Card temp = deck[i];
    deck[i] = deck[j];
    deck[j] = temp;
  }
}

void deal_cards(Card deck[], Player players[]) {
  for (int i = 0; i < MAX_PLAYERS; i++) {
    for (int j = 0; j < MAX_CARDS; j++) {
      players[i].hand.cards[j] = deck[i * MAX_CARDS + j];
    }
    players[i].hand.num_cards = MAX_CARDS;
  }
}

int compare_cards(Card card1, Card card2) {
  if (card1.rank == card2.rank) {
    return 0;
  } else if (card1.rank > card2.rank) {
    return 1;
  } else {
    return -1;
  }
}

int compare_hands(Hand hand1, Hand hand2) {
  int result = 0;
  for (int i = 0; i < hand1.num_cards; i++) {
    result += compare_cards(hand1.cards[i], hand2.cards[i]);
  }
  return result;
}

int check_win(Hand hand) {
  if (hand.num_cards >= MIN_CARDS_TO_WIN) {
    return 1;
  } else {
    return 0;
  }
}

int main() {
  Card deck[MAX_CARDS];
  for (int i = 0; i < MAX_CARDS; i++) {
    deck[i].rank = i % 13 + 2;
    deck[i].suit = i / 13 + 1;
  }

  shuffle_deck(deck);

  Player players[MAX_PLAYERS];
  deal_cards(deck, players);

  for (int i = 0; i < MAX_PLAYERS; i++) {
    printf("Player %d's hand:\n", i + 1);
    print_hand(players[i].hand);
  }

  int winner = -1;
  for (int i = 0; i < MAX_PLAYERS; i++) {
    if (check_win(players[i].hand)) {
      winner = i;
      break;
    }
  }

  if (winner != -1) {
    printf("Player %d wins!\n", winner + 1);
  } else {
    printf("No winner.\n");
  }

  return 0;
}