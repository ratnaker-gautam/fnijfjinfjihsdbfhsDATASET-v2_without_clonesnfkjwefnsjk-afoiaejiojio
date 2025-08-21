//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 10
#define MAX_PLAYERS 4

typedef struct {
  char name[20];
  int score;
  int x, y;
} Player;

typedef struct {
  char board[BOARD_SIZE][BOARD_SIZE];
  int num_players;
  Player players[MAX_PLAYERS];
} Board;

void init_board(Board *board) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board->board[i][j] = '.';
    }
  }
  board->num_players = 0;
}

void print_board(Board *board) {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board->board[i][j]);
    }
    printf("\n");
  }
}

int place_player(Board *board, Player *player) {
  if (board->num_players >= MAX_PLAYERS) {
    return -1;
  }
  board->players[board->num_players++] = *player;
  board->board[player->x][player->y] = player->name[0];
  return 0;
}

int move_player(Board *board, Player *player, int dx, int dy) {
  if (player->x + dx < 0 || player->x + dx >= BOARD_SIZE ||
      player->y + dy < 0 || player->y + dy >= BOARD_SIZE) {
    return -1;
  }
  board->board[player->x][player->y] = '.';
  player->x += dx;
  player->y += dy;
  board->board[player->x][player->y] = player->name[0];
  return 0;
}

int main() {
  Board board;
  init_board(&board);

  Player player1 = {"Alice", 0, 0, 0};
  Player player2 = {"Bob", 0, 9, 9};
  place_player(&board, &player1);
  place_player(&board, &player2);

  print_board(&board);

  while (1) {
    char input[10];
    printf("Enter a move for %s (e.g. w, a, s, d): ", player1.name);
    scanf("%s", input);
    switch (input[0]) {
      case 'w':
        move_player(&board, &player1, -1, 0);
        break;
      case 'a':
        move_player(&board, &player1, 0, -1);
        break;
      case 's':
        move_player(&board, &player1, 1, 0);
        break;
      case 'd':
        move_player(&board, &player1, 0, 1);
        break;
      default:
        printf("Invalid move\n");
        break;
    }

    print_board(&board);

    if (player1.x == player2.x && player1.y == player2.y) {
      printf("Tie game!\n");
      break;
    } else if (player1.x == player2.x && player1.y == player2.y) {
      printf("Player 2 wins!\n");
      break;
    }
  }

  return 0;
}