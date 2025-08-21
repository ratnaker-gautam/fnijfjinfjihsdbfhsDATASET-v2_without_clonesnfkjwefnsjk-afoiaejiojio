//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 3

typedef enum {
  EMPTY,
  PLAYER1,
  PLAYER2
} player_t;

typedef struct {
  player_t board[BOARD_SIZE][BOARD_SIZE];
  player_t winner;
} game_t;

void print_board(game_t *game) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (game->board[i][j]) {
        case EMPTY:
          printf(" ");
          break;
        case PLAYER1:
          printf("X");
          break;
        case PLAYER2:
          printf("O");
          break;
      }
    }
    printf("\n");
  }
}

int check_winner(game_t *game) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (game->board[i][0] != EMPTY && game->board[i][0] == game->board[i][1] && game->board[i][1] == game->board[i][2]) {
      game->winner = game->board[i][0];
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (game->board[0][j] != EMPTY && game->board[0][j] == game->board[1][j] && game->board[1][j] == game->board[2][j]) {
      game->winner = game->board[0][j];
      return 1;
    }
  }

  // Check diagonals
  if (game->board[0][0] != EMPTY && game->board[0][0] == game->board[1][1] && game->board[1][1] == game->board[2][2]) {
    game->winner = game->board[0][0];
    return 1;
  }

  if (game->board[0][2] != EMPTY && game->board[0][2] == game->board[1][1] && game->board[1][1] == game->board[2][0]) {
    game->winner = game->board[0][2];
    return 1;
  }

  return 0;
}

int get_ai_move(game_t *game) {
  int move = -1;

  // Check if the AI can win in one move
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game->board[i][j] == EMPTY) {
        game->board[i][j] = PLAYER2;
        if (check_winner(game)) {
          move = i * BOARD_SIZE + j;
          game->board[i][j] = EMPTY;
          return move;
        }
        game->board[i][j] = EMPTY;
      }
    }
  }

  // Check if the human can win in one move
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game->board[i][j] == EMPTY) {
        game->board[i][j] = PLAYER1;
        if (check_winner(game)) {
          move = i * BOARD_SIZE + j;
          game->board[i][j] = EMPTY;
          return move;
        }
        game->board[i][j] = EMPTY;
      }
    }
  }

  // Otherwise, choose a random move
  while (move == -1) {
    int i = rand() % BOARD_SIZE;
    int j = rand() % BOARD_SIZE;
    if (game->board[i][j] == EMPTY) {
      move = i * BOARD_SIZE + j;
    }
  }

  return move;
}

int main() {
  game_t game;
  memset(&game, 0, sizeof(game));

  while (1) {
    print_board(&game);

    int move;
    if (game.winner == EMPTY) {
      printf("Your move: ");
      scanf("%d", &move);
      if (move < 0 || move >= BOARD_SIZE * BOARD_SIZE) {
        printf("Invalid move!\n");
        continue;
      }
      int i = move / BOARD_SIZE;
      int j = move % BOARD_SIZE;
      if (game.board[i][j] != EMPTY) {
        printf("Invalid move!\n");
        continue;
      }
      game.board[i][j] = PLAYER1;
    }

    if (check_winner(&game)) {
      print_board(&game);
      if (game.winner == PLAYER1) {
        printf("You win!\n");
      } else if (game.winner == PLAYER2) {
        printf("AI wins!\n");
      } else {
        printf("Tie!\n");
      }
      break;
    }

    move = get_ai_move(&game);
    int i = move / BOARD_SIZE;
    int j = move % BOARD_SIZE;
    game.board[i][j] = PLAYER2;

    if (check_winner(&game)) {
      print_board(&game);
      if (game.winner == PLAYER1) {
        printf("You win!\n");
      } else if (game.winner == PLAYER2) {
        printf("AI wins!\n");
      } else {
        printf("Tie!\n");
      }
      break;
    }
  }

  return 0;
}