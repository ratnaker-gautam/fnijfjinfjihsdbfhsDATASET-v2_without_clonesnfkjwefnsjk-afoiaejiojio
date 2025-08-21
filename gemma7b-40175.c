//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPACE ' '
#define PLAYER_X 'X'
#define PLAYER_O 'O'

int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                              {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                              {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}};

int main() {
  int player_turn = 1;
  int game_won = 0;
  int move_made = 0;

  // Initialize the board
  init_board();

  // Play the game
  while (!game_won && move_made < BOARD_SIZE * BOARD_SIZE) {
    // Get the player's move
    get_move(&player_turn);

    // Make the move
    make_move(player_turn);

    // Check if the player has won
    game_won = check_win();

    // Switch turns
    player_turn *= -1;
  }

  // End the game
  end_game();

  return 0;
}

void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = EMPTY_SPACE;
    }
  }
}

void get_move(int *player_turn) {
  int move;

  // Get the player's move
  printf("Enter your move (1-9): ");
  scanf("%d", &move);

  // Validate the move
  while (!valid_move(move)) {
    printf("Invalid move. Please try again: ");
    scanf("%d", &move);
  }

  // Record the move
  board[move/BOARD_SIZE][move%BOARD_SIZE] = PLAYER_X;

  // Update the player's turn
  *player_turn *= -1;
}

void make_move(int player_turn) {
  int move;

  // Get the player's move
  printf("Enter your move (1-9): ");
  scanf("%d", &move);

  // Validate the move
  while (!valid_move(move)) {
    printf("Invalid move. Please try again: ");
    scanf("%d", &move);
  }

  // Record the move
  board[move/BOARD_SIZE][move%BOARD_SIZE] = PLAYER_X;
}

int check_win() {
  // Check if the player has won in a row
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != EMPTY_SPACE) {
      return 1;
    }
  }

  // Check if the player has won in a column
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] != EMPTY_SPACE) {
      return 1;
    }
  }

  // Check if the player has won in a diagonal
  if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != EMPTY_SPACE) {
    return 1;
  }

  // If there has not been a win, return 0
  return 0;
}

void end_game() {
  printf("Game over! Thank you for playing.\n");
}

int valid_move(int move) {
  // Check if the move is within the board bounds
  if (move < 1 || move > BOARD_SIZE * BOARD_SIZE) {
    return 0;
  }

  // Check if the move has already been made
  if (board[move/BOARD_SIZE][move%BOARD_SIZE] != EMPTY_SPACE) {
    return 0;
  }

  // If the move is valid, return 1
  return 1;
}