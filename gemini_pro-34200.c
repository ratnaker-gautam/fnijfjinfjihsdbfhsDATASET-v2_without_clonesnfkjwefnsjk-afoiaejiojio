//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define the board size
#define BOARD_SIZE 8

// Define the player types
#define PLAYER_ONE 'X'
#define PLAYER_TWO 'O'

// Define the board
char board[BOARD_SIZE][BOARD_SIZE];

// Define the function to print the board
void print_board() {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Define the function to get the player input
void get_player_input(char player, int *row, int *col) {
  printf("Player %c, enter your move (row, col): ", player);
  scanf("%d %d", row, col);
}

// Define the function to check if the move is valid
int is_valid_move(char player, int row, int col) {
  // Check if the row and column are within the bounds of the board
  if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
    return 0;
  }

  // Check if the square is empty
  if (board[row][col] != ' ') {
    return 0;
  }

  // Check if the player is trying to move a piece that is not their own
  if (player == PLAYER_ONE && board[row][col] != PLAYER_ONE) {
    return 0;
  }
  if (player == PLAYER_TWO && board[row][col] != PLAYER_TWO) {
    return 0;
  }

  return 1;
}

// Define the function to make the move
void make_move(char player, int row, int col) {
  // Place the player's piece on the board
  board[row][col] = player;
}

// Define the function to check if the game is over
int is_game_over() {
  // Check if there are no more moves available for either player
  int no_moves_available = 1;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        no_moves_available = 0;
      }
    }
  }

  return no_moves_available;
}

// Define the function to declare the winner
char get_winner() {
  // Check if player one has more pieces on the board than player two
  int player_one_pieces = 0;
  int player_two_pieces = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == PLAYER_ONE) {
        player_one_pieces++;
      } else if (board[i][j] == PLAYER_TWO) {
        player_two_pieces++;
      }
    }
  }

  if (player_one_pieces > player_two_pieces) {
    return PLAYER_ONE;
  } else if (player_two_pieces > player_one_pieces) {
    return PLAYER_TWO;
  } else {
    return ' ';
  }
}

int main() {
  // Initialize the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }

  // Place the starting pieces on the board
  for (int i = 0; i < BOARD_SIZE; i++) {
    board[i][0] = PLAYER_ONE;
    board[i][BOARD_SIZE - 1] = PLAYER_TWO;
  }

  // Print the board
  print_board();

  // Get player input
  int row, col;
  char player = PLAYER_ONE;
  while (!is_game_over()) {
    get_player_input(player, &row, &col);

    // Check if the move is valid
    if (is_valid_move(player, row, col)) {
      // Make the move
      make_move(player, row, col);

      // Print the board
      print_board();

      // Check if the game is over
      if (is_game_over()) {
        // Declare the winner
        char winner = get_winner();
        if (winner == PLAYER_ONE) {
          printf("Player One wins!\n");
        } else if (winner == PLAYER_TWO) {
          printf("Player Two wins!\n");
        } else {
          printf("The game is a draw!\n");
        }
      } else {
        // Switch players
        if (player == PLAYER_ONE) {
          player = PLAYER_TWO;
        } else {
          player = PLAYER_ONE;
        }
      }
    } else {
      printf("Invalid move. Please try again.\n");
    }
  }

  return 0;
}