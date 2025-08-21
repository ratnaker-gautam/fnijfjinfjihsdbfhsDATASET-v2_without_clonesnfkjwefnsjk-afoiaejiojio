//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: Ken Thompson
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 8
#define MAX_CARDS 52
#define MAX_HAND 7

struct card {
  int rank;
  int suit;
};

struct hand {
  struct card cards[MAX_HAND];
  int num_cards;
};

struct player {
  int chips;
  int bet;
  struct hand hand;
};

struct game {
  struct player players[MAX_PLAYERS];
  int num_players;
  int current_player;
  int pot;
  int min_bet;
  struct card deck[MAX_CARDS];
  int num_cards_in_deck;
};

void shuffle_deck(struct game *game) {
  int i, j, k;
  for (i = 0; i < game->num_cards_in_deck; i++) {
    j = rand() % game->num_cards_in_deck;
    k = game->deck[i].rank;
    game->deck[i].rank = game->deck[j].rank;
    game->deck[j].rank = k;
  }
}

void deal_cards(struct game *game) {
  int i, j, k;
  for (i = 0; i < game->num_players; i++) {
    for (j = 0; j < MAX_HAND; j++) {
      k = rand() % game->num_cards_in_deck;
      game->players[i].hand.cards[j] = game->deck[k];
      game->num_cards_in_deck--;
    }
  }
}

void print_hand(struct hand *hand) {
  int i;
  for (i = 0; i < hand->num_cards; i++) {
    printf("%s of %s\n",
           hand->cards[i].rank == 1 ? "Ace"
                                   : hand->cards[i].rank == 11 ? "Jack"
                                                                : hand->cards[i].rank == 12 ? "Queen"
                                                                                               : hand->cards[i].rank == 13 ? "King"
                                                                                                                            : "?",
           hand->cards[i].suit == 0 ? "Clubs"
                                   : hand->cards[i].suit == 1 ? "Diamonds"
                                                               : hand->cards[i].suit == 2 ? "Hearts"
                                                                                          : "Spades");
  }
}

void print_game(struct game *game) {
  int i;
  for (i = 0; i < game->num_players; i++) {
    printf("Player %d:\n", i + 1);
    printf("  Chips: %d\n", game->players[i].chips);
    printf("  Bet: %d\n", game->players[i].bet);
    printf("  Hand:\n");
    print_hand(&game->players[i].hand);
  }
  printf("Pot: %d\n", game->pot);
  printf("Current player: %d\n", game->current_player + 1);
}

int main(int argc, char **argv) {
  srand(time(NULL));
  struct game game;
  int i;
  for (i = 0; i < MAX_PLAYERS; i++) {
    game.players[i].chips = 100;
    game.players[i].bet = 0;
    game.players[i].hand.num_cards = 0;
  }
  game.num_players = 2;
  game.current_player = 0;
  game.pot = 0;
  game.min_bet = 1;
  for (i = 0; i < MAX_CARDS; i++) {
    game.deck[i].rank = i % 13 + 1;
    game.deck[i].suit = i / 13;
  }
  game.num_cards_in_deck = MAX_CARDS;
  shuffle_deck(&game);
  deal_cards(&game);
  print_game(&game);
  return 0;
}