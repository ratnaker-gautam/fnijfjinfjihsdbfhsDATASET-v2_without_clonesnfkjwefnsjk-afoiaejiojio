//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PLAYERS 4
#define MAX_MOVES 100

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  char name[20];
  Point position;
  int score;
} Player;

typedef struct {
  Player players[MAX_PLAYERS];
  int num_players;
  int current_player;
  int board[10][10];
} Game;

void init_game(Game *game) {
  game->num_players = 0;
  game->current_player = 0;
  for (int i = 0; i < MAX_PLAYERS; i++) {
    strcpy(game->players[i].name, "");
    game->players[i].position.x = -1;
    game->players[i].position.y = -1;
    game->players[i].score = 0;
  }
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      game->board[i][j] = 0;
    }
  }
}

void add_player(Game *game, char *name) {
  if (game->num_players >= MAX_PLAYERS) {
    printf("Error: Too many players.\n");
    return;
  }
  strcpy(game->players[game->num_players].name, name);
  game->players[game->num_players].position.x = -1;
  game->players[game->num_players].position.y = -1;
  game->players[game->num_players].score = 0;
  game->num_players++;
}

void print_board(Game *game) {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      if (game->board[i][j] == 0) {
        printf(" ");
      } else {
        printf("%d", game->board[i][j]);
      }
    }
    printf("\n");
  }
}

void move_player(Game *game, int player_num, int dx, int dy) {
  if (player_num < 0 || player_num >= game->num_players) {
    printf("Error: Invalid player number.\n");
    return;
  }
  if (dx < -1 || dx > 1 || dy < -1 || dy > 1) {
    printf("Error: Invalid move.\n");
    return;
  }
  if (game->players[player_num].position.x + dx < 0 || game->players[player_num].position.x + dx >= 10 ||
      game->players[player_num].position.y + dy < 0 || game->players[player_num].position.y + dy >= 10) {
    printf("Error: Move out of bounds.\n");
    return;
  }
  if (game->board[game->players[player_num].position.x + dx][game->players[player_num].position.y + dy] !=
      0) {
    printf("Error: Move to occupied square.\n");
    return;
  }
  game->players[player_num].position.x += dx;
  game->players[player_num].position.y += dy;
}

int main() {
  Game game;
  init_game(&game);

  add_player(&game, "Player 1");
  add_player(&game, "Player 2");
  add_player(&game, "Player 3");
  add_player(&game, "Player 4");

  print_board(&game);

  move_player(&game, 0, 1, 0);
  move_player(&game, 1, 0, 1);
  move_player(&game, 2, -1, 0);
  move_player(&game, 3, 0, -1);

  print_board(&game);

  return 0;
}