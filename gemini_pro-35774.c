//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define BOARD_SIZE 10

typedef struct {
  char name[20];
  int score;
  int x;
  int y;
} player_t;

typedef struct {
  char board[BOARD_SIZE][BOARD_SIZE];
  int num_players;
  player_t players[MAX_PLAYERS];
} game_t;

void init_game(game_t *game) {
  memset(game->board, 0, sizeof(game->board));
  game->num_players = 0;
}

void add_player(game_t *game, char *name) {
  if (game->num_players < MAX_PLAYERS) {
    strcpy(game->players[game->num_players].name, name);
    game->players[game->num_players].score = 0;
    game->players[game->num_players].x = rand() % BOARD_SIZE;
    game->players[game->num_players].y = rand() % BOARD_SIZE;
    game->num_players++;
  }
}

void print_board(game_t *game) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game->board[i][j] == 0) {
        printf(" ");
      } else {
        printf("%c", game->board[i][j]);
      }
    }
    printf("\n");
  }
}

void move_player(game_t *game, player_t *player, int dx, int dy) {
  if (player->x + dx < 0 || player->x + dx >= BOARD_SIZE ||
      player->y + dy < 0 || player->y + dy >= BOARD_SIZE) {
    return;
  }

  if (game->board[player->x + dx][player->y + dy] != 0) {
    return;
  }

  player->x += dx;
  player->y += dy;
}

int main() {
  game_t game;
  init_game(&game);

  // Add some players
  add_player(&game, "Alice");
  add_player(&game, "Bob");
  add_player(&game, "Carol");
  add_player(&game, "Dave");

  // Print the initial board
  print_board(&game);

  // Get player input
  while (1) {
    for (int i = 0; i < game.num_players; i++) {
      char input[20];
      printf("%s's turn: ", game.players[i].name);
      scanf("%s", input);

      if (strcmp(input, "w") == 0) {
        move_player(&game, &game.players[i], 0, -1);
      } else if (strcmp(input, "a") == 0) {
        move_player(&game, &game.players[i], -1, 0);
      } else if (strcmp(input, "s") == 0) {
        move_player(&game, &game.players[i], 0, 1);
      } else if (strcmp(input, "d") == 0) {
        move_player(&game, &game.players[i], 1, 0);
      } else if (strcmp(input, "q") == 0) {
        return 0;
      }

      // Print the updated board
      print_board(&game);
    }
  }

  return 0;
}