//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: active
#include <stdio.h>
#include <stdlib.h>

// Board size
#define BOARD_SIZE 8

// Player types
#define PLAYER_1 'X'
#define PLAYER_2 'O'

// Board representation
char board[BOARD_SIZE][BOARD_SIZE];

// Function to print the board
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to get valid moves for a given player
int get_valid_moves(char player, int *moves[BOARD_SIZE * BOARD_SIZE]) {
  int num_moves = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      // Check if the cell is occupied by the player
      if (board[i][j] == player) {
        // Check if the cell to the right is empty
        if (j + 1 < BOARD_SIZE && board[i][j + 1] == ' ') {
          moves[num_moves][0] = i;
          moves[num_moves][1] = j;
          moves[num_moves][2] = i;
          moves[num_moves][3] = j + 1;
          num_moves++;
        }

        // Check if the cell to the left is empty
        if (j - 1 >= 0 && board[i][j - 1] == ' ') {
          moves[num_moves][0] = i;
          moves[num_moves][1] = j;
          moves[num_moves][2] = i;
          moves[num_moves][3] = j - 1;
          num_moves++;
        }

        // Check if the cell to the top is empty
        if (i - 1 >= 0 && board[i - 1][j] == ' ') {
          moves[num_moves][0] = i;
          moves[num_moves][1] = j;
          moves[num_moves][2] = i - 1;
          moves[num_moves][3] = j;
          num_moves++;
        }

        // Check if the cell to the bottom is empty
        if (i + 1 < BOARD_SIZE && board[i + 1][j] == ' ') {
          moves[num_moves][0] = i;
          moves[num_moves][1] = j;
          moves[num_moves][2] = i + 1;
          moves[num_moves][3] = j;
          num_moves++;
        }
      }
    }
  }

  return num_moves;
}

// Function to make a move for a given player
void make_move(char player, int move[4]) {
  int i1 = move[0];
  int j1 = move[1];
  int i2 = move[2];
  int j2 = move[3];

  // Move the piece
  board[i2][j2] = board[i1][j1];
  board[i1][j1] = ' ';

  // Check if the piece has become a king
  if ((player == PLAYER_1 && i2 == 0) || (player == PLAYER_2 && i2 == BOARD_SIZE - 1)) {
    board[i2][j2] = player + 32;
  }
}

// Function to check if a player has won
int check_win(char player) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == player) {
        return 0;
      }
    }
  }

  return 1;
}

// Main function
int main() {
  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if ((i + j) % 2 == 0) {
        board[i][j] = ' ';
      } else if (i < 3) {
        board[i][j] = PLAYER_2;
      } else if (i > 4) {
        board[i][j] = PLAYER_1;
      }
    }
  }

  // Print the board
  print_board();

  // Get the valid moves for player 1
  int moves1[BOARD_SIZE * BOARD_SIZE][4];
  int num_moves1 = get_valid_moves(PLAYER_1, moves1);

  // Get the valid moves for player 2
  int moves2[BOARD_SIZE * BOARD_SIZE][4];
  int num_moves2 = get_valid_moves(PLAYER_2, moves2);

  // While neither player has won
  while (!check_win(PLAYER_1) && !check_win(PLAYER_2)) {
    // Player 1's turn
    if (num_moves1 > 0) {
      // Get a random move
      int move_index = rand() % num_moves1;

      // Make the move
      make_move(PLAYER_1, moves1[move_index]);

      // Print the board
      print_board();

      // Get the valid moves for player 2
      num_moves2 = get_valid_moves(PLAYER_2, moves2);
    } else {
      printf("Player 1 has no valid moves!\n");
    }

    // Player 2's turn
    if (num_moves2 > 0) {
      // Get a random move
      int move_index = rand() % num_moves2;

      // Make the move
      make_move(PLAYER_2, moves2[move_index]);

      // Print the board
      print_board();

      // Get the valid moves for player 1
      num_moves1 = get_valid_moves(PLAYER_1, moves1);
    } else {
      printf("Player 2 has no valid moves!\n");
    }
  }

  // Check who won
  if (check_win(PLAYER_1)) {
    printf("Player 1 wins!\n");
  } else if (check_win(PLAYER_2)) {
    printf("Player 2 wins!\n");
  } else {
    printf("Draw!\n");
  }

  return 0;
}