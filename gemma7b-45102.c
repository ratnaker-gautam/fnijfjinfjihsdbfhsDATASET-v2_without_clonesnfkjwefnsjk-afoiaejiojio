//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: interoperable
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SLOT 0
#define PLAYER_ONE 1
#define PLAYER_TWO 2

#define MOVE_INVALID -1
#define MOVE_SUCCESS 0
#define MOVE_REPEAT 1

int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT},
                              {EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT},
                              {EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT}};

int get_available_move(int player) {
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      if (board[r][c] == EMPTY_SLOT && board[r][c] != player) {
        return MOVE_SUCCESS;
      }
    }
  }
  return MOVE_INVALID;
}

int make_move(int move, int player) {
  if (move < 0 || move >= BOARD_SIZE * BOARD_SIZE) {
    return MOVE_INVALID;
  }
  int r = move / BOARD_SIZE;
  int c = move % BOARD_SIZE;
  if (board[r][c] != EMPTY_SLOT) {
    return MOVE_REPEAT;
  }
  board[r][c] = player;
  return MOVE_SUCCESS;
}

int main() {
  srand(time(NULL));
  int player = PLAYER_ONE;
  int move;
  int game_state = MOVE_SUCCESS;

  // Initialize the board
  for (int r = 0; r < BOARD_SIZE; r++) {
    for (int c = 0; c < BOARD_SIZE; c++) {
      board[r][c] = EMPTY_SLOT;
    }
  }

  // Play the game
  while (game_state == MOVE_SUCCESS) {
    // Get the available move
    move = get_available_move(player);

    // Make the move
    if (move != MOVE_INVALID) {
      make_move(move, player);
    } else {
      game_state = MOVE_INVALID;
    }

    // Switch players
    player = (player == PLAYER_ONE) ? PLAYER_TWO : PLAYER_ONE;
  }

  // Check the game state
  if (game_state == MOVE_INVALID) {
    printf("Invalid move.\n");
  } else if (board[0][0] == player) {
    printf("Player %d won!\n", player);
  } else {
    printf("It's a draw.\n");
  }

  return 0;
}