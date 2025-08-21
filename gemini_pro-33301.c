//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52
#define MAX_HAND 10

typedef struct {
  int rank;
  int suit;
} Card;

typedef struct {
  Card hand[MAX_HAND];
  int num_cards;
} Player;

typedef struct {
  Player players[MAX_PLAYERS];
  int num_players;
  Card deck[MAX_CARDS];
  int num_cards_in_deck;
} Game;

void create_deck(Game *game) {
  int i, j;
  for (i = 0; i < 4; i++) {
    for (j = 0; j < 13; j++) {
      game->deck[i * 13 + j].rank = j + 1;
      game->deck[i * 13 + j].suit = i;
    }
  }
  game->num_cards_in_deck = MAX_CARDS;
}

void shuffle_deck(Game *game) {
  int i, j;
  Card temp;
  for (i = 0; i < game->num_cards_in_deck; i++) {
    j = rand() % game->num_cards_in_deck;
    temp = game->deck[i];
    game->deck[i] = game->deck[j];
    game->deck[j] = temp;
  }
}

void deal_cards(Game *game) {
  int i, j;
  for (i = 0; i < game->num_players; i++) {
    for (j = 0; j < MAX_HAND; j++) {
      game->players[i].hand[j] = game->deck[game->num_cards_in_deck - 1];
      game->num_cards_in_deck--;
      game->players[i].num_cards++;
    }
  }
}

void print_hand(Player *player) {
  int i;
  for (i = 0; i < player->num_cards; i++) {
    printf("%d%c ", player->hand[i].rank, player->hand[i].suit + 'A');
  }
  printf("\n");
}

int main() {
  Game game;
  int i;

  game.num_players = MAX_PLAYERS;

  create_deck(&game);
  shuffle_deck(&game);
  deal_cards(&game);

  for (i = 0; i < game.num_players; i++) {
    printf("Player %d's hand: ", i + 1);
    print_hand(&game.players[i]);
  }

  return 0;
}