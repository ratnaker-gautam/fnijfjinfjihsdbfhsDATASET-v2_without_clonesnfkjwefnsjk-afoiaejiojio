//Code Llama-13B DATASET v1.0 Category: Memory management ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 100

struct Player {
  char name[MAX_NAME_LENGTH];
  int score;
  int health;
};

struct Game {
  struct Player players[MAX_PLAYERS];
  int num_players;
  int current_player;
};

void add_player(struct Game *game, char *name) {
  if (game->num_players < MAX_PLAYERS) {
    strcpy(game->players[game->num_players].name, name);
    game->players[game->num_players].score = 0;
    game->players[game->num_players].health = 100;
    game->num_players++;
  }
}

void remove_player(struct Game *game, int index) {
  if (index >= 0 && index < game->num_players) {
    game->num_players--;
    for (int i = index; i < game->num_players; i++) {
      game->players[i] = game->players[i + 1];
    }
  }
}

void update_player(struct Game *game, int index, int score, int health) {
  if (index >= 0 && index < game->num_players) {
    game->players[index].score += score;
    game->players[index].health += health;
  }
}

void display_players(struct Game *game) {
  for (int i = 0; i < game->num_players; i++) {
    printf("Player %d: %s, score: %d, health: %d\n", i + 1, game->players[i].name, game->players[i].score, game->players[i].health);
  }
}

int main() {
  struct Game game = {0};

  add_player(&game, "Alice");
  add_player(&game, "Bob");
  add_player(&game, "Charlie");

  update_player(&game, 0, 10, 20);
  update_player(&game, 1, 5, 10);
  update_player(&game, 2, 15, 5);

  display_players(&game);

  remove_player(&game, 1);

  display_players(&game);

  return 0;
}