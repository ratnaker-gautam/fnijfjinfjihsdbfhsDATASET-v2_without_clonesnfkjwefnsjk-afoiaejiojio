//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52
#define MAX_HAND_SIZE 13

typedef struct {
  int rank;
  int suit;
} Card;

typedef struct {
  Card cards[MAX_HAND_SIZE];
  int num_cards;
} Hand;

typedef struct {
  Hand hands[MAX_PLAYERS];
  int num_players;
  int current_player;
  int trump_suit;
  int led_suit;
  Card led_card;
} Game;

void shuffle_deck(Card deck[]) {
  int i, j, k;
  for (i = 0; i < MAX_CARDS; i++) {
    deck[i].rank = i % 13;
    deck[i].suit = i / 13;
  }
  for (i = 0; i < MAX_CARDS; i++) {
    j = rand() % MAX_CARDS;
    k = deck[i].rank;
    deck[i].rank = deck[j].rank;
    deck[j].rank = k;
    k = deck[i].suit;
    deck[i].suit = deck[j].suit;
    deck[j].suit = k;
  }
}

void deal_cards(Game *game, Card deck[]) {
  int i, j;
  for (i = 0; i < game->num_players; i++) {
    for (j = 0; j < MAX_HAND_SIZE; j++) {
      game->hands[i].cards[j] = deck[i * MAX_HAND_SIZE + j];
    }
    game->hands[i].num_cards = MAX_HAND_SIZE;
  }
}

void print_hand(Hand hand) {
  int i;
  for (i = 0; i < hand.num_cards; i++) {
    printf("%s of %s\n", get_rank_string(hand.cards[i].rank), get_suit_string(hand.cards[i].suit));
  }
}

void print_game(Game game) {
  int i;
  printf("Current player: %d\n", game.current_player);
  printf("Trump suit: %s\n", get_suit_string(game.trump_suit));
  printf("Led suit: %s\n", get_suit_string(game.led_suit));
  printf("Led card: %s of %s\n", get_rank_string(game.led_card.rank), get_suit_string(game.led_card.suit));
  for (i = 0; i < game.num_players; i++) {
    printf("Player %d:\n", i);
    print_hand(game.hands[i]);
  }
}

int get_rank_string(int rank) {
  switch (rank) {
    case 0:
      return "Two";
    case 1:
      return "Three";
    case 2:
      return "Four";
    case 3:
      return "Five";
    case 4:
      return "Six";
    case 5:
      return "Seven";
    case 6:
      return "Eight";
    case 7:
      return "Nine";
    case 8:
      return "Ten";
    case 9:
      return "Jack";
    case 10:
      return "Queen";
    case 11:
      return "King";
    case 12:
      return "Ace";
  }
  return "Invalid rank";
}

int get_suit_string(int suit) {
  switch (suit) {
    case 0:
      return "Hearts";
    case 1:
      return "Diamonds";
    case 2:
      return "Clubs";
    case 3:
      return "Spades";
  }
  return "Invalid suit";
}

int main() {
  srand(time(NULL));
  Card deck[MAX_CARDS];
  Game game;
  int i, j;
  shuffle_deck(deck);
  game.num_players = MAX_PLAYERS;
  deal_cards(&game, deck);
  game.current_player = 0;
  game.trump_suit = rand() % 4;
  print_game(game);
  return 0;
}