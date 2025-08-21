//GEMINI-pro DATASET v1.0 Category: Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52
#define MAX_HANDS 10

struct card {
  int suit;
  int rank;
};

struct player {
  char name[32];
  struct card hand[MAX_HANDS];
  int num_cards;
};

struct game {
  struct player players[MAX_PLAYERS];
  struct card deck[MAX_CARDS];
  int num_players;
  int num_cards_in_deck;
};

void shuffle_deck(struct game *game) {
  int i, j, k;
  struct card temp;

  for (i = 0; i < game->num_cards_in_deck; i++) {
    j = rand() % game->num_cards_in_deck;
    k = rand() % game->num_cards_in_deck;

    temp = game->deck[j];
    game->deck[j] = game->deck[k];
    game->deck[k] = temp;
  }
}

void deal_cards(struct game *game) {
  int i, j, k;

  for (i = 0; i < game->num_players; i++) {
    for (j = 0; j < MAX_HANDS; j++) {
      game->players[i].hand[j].suit = -1;
      game->players[i].hand[j].rank = -1;
    }
    game->players[i].num_cards = 0;
  }

  for (i = 0; i < game->num_cards_in_deck; i++) {
    j = rand() % game->num_players;
    k = game->players[j].num_cards;

    game->players[j].hand[k].suit = game->deck[i].suit;
    game->players[j].hand[k].rank = game->deck[i].rank;
    game->players[j].num_cards++;
  }
}

void print_card(struct card card) {
  char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
  char *ranks[] = {"Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King"};

  printf("%s of %s\n", ranks[card.rank], suits[card.suit]);
}

void print_hand(struct player player) {
  int i;

  for (i = 0; i < player.num_cards; i++) {
    print_card(player.hand[i]);
  }
}

void print_game(struct game game) {
  int i;

  for (i = 0; i < game.num_players; i++) {
    printf("Player %d:\n", i + 1);
    print_hand(game.players[i]);
    printf("\n");
  }
}

int main(int argc, char **argv) {
  struct game game;
  int i, j;

  srand(time(NULL));

  game.num_players = 4;
  game.num_cards_in_deck = 52;

  for (i = 0; i < MAX_CARDS; i++) {
    game.deck[i].suit = i / 13;
    game.deck[i].rank = i % 13;
  }

  shuffle_deck(&game);
  deal_cards(&game);
  print_game(game);

  return 0;
}