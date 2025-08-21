//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Define the board size
#define BOARD_SIZE 8

// Define the player types
#define PLAYER1 1
#define PLAYER2 2

// Define the piece types
#define EMPTY 0
#define RED 1
#define BLACK 2
#define KING 3

// Define the game state
#define IN_PROGRESS 0
#define PLAYER1_WON 1
#define PLAYER2_WON 2

// Define the move directions
#define UP_LEFT -9
#define UP_RIGHT -7
#define DOWN_LEFT 7
#define DOWN_RIGHT 9

// Define the king move directions
#define UP_LEFT_KING -10
#define UP_RIGHT_KING -8
#define DOWN_LEFT_KING 8
#define DOWN_RIGHT_KING 10

// Create the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Create the player turns
int player_turn = PLAYER1;

// Create the game state
int game_state = IN_PROGRESS;

// Function to initialize the game board
void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      // Set the empty squares to EMPTY
      if ((i + j) % 2 == 0) {
        board[i][j] = EMPTY;
      }
      // Set the red pieces to RED
      else if (i < 3) {
        board[i][j] = RED;
      }
      // Set the black pieces to BLACK
      else if (i > 4) {
        board[i][j] = BLACK;
      }
    }
  }
}

// Function to print the game board
void print_board() {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
        case EMPTY:
          printf("  ");
          break;
        case RED:
          printf("R ");
          break;
        case BLACK:
          printf("B ");
          break;
        case KING:
          printf("K ");
          break;
      }
    }
    printf("\n");
  }
}

// Function to get the player input
int get_player_input() {
  int input;
  printf("Enter your move (row, column): ");
  scanf("%d %d", &input, &input);
  return input;
}

// Function to check if the move is valid
int is_valid_move(int row, int col) {
  // Check if the square is empty
  if (board[row][col] != EMPTY) {
    return 0;
  }

  // Check if the move is in the correct direction
  if (player_turn == PLAYER1) {
    if (row - 1 < 0 || col - 1 < 0 || col + 1 >= BOARD_SIZE) {
      return 0;
    }
    if (board[row - 1][col - 1] == BLACK || board[row - 1][col + 1] == BLACK) {
      return 1;
    }
  } else if (player_turn == PLAYER2) {
    if (row + 1 >= BOARD_SIZE || col - 1 < 0 || col + 1 >= BOARD_SIZE) {
      return 0;
    }
    if (board[row + 1][col - 1] == RED || board[row + 1][col + 1] == RED) {
      return 1;
    }
  }

  return 0;
}

// Function to make the move
void make_move(int row, int col) {
  // Set the square to the player's piece
  board[row][col] = player_turn;

  // Check if the piece has become a king
  if (player_turn == PLAYER1 && row == 0) {
    board[row][col] = KING;
  } else if (player_turn == PLAYER2 && row == BOARD_SIZE - 1) {
    board[row][col] = KING;
  }

  // Check if the player has won
  int player1_pieces = 0;
  int player2_pieces = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == RED || board[i][j] == KING) {
        player1_pieces++;
      } else if (board[i][j] == BLACK || board[i][j] == KING) {
        player2_pieces++;
      }
    }
  }
  if (player1_pieces == 0) {
    game_state = PLAYER2_WON;
  } else if (player2_pieces == 0) {
    game_state = PLAYER1_WON;
  }
}

// Function to play the game
void play_game() {
  // Initialize the game board
  initialize_board();

  // Print the game board
  print_board();

  // While the game is in progress
  while (game_state == IN_PROGRESS) {
    // Get the player input
    int row = get_player_input();
    int col = get_player_input();

    // Check if the move is valid
    if (!is_valid_move(row, col)) {
      printf("Invalid move. Please try again.\n");
      continue;
    }

    // Make the move
    make_move(row, col);

    // Print the game board
    print_board();

    // Change the player turn
    player_turn = 3 - player_turn;
  }

  // Print the game state
  if (game_state == PLAYER1_WON) {
    printf("Player 1 wins!\n");
  } else if (game_state == PLAYER2_WON) {
    printf("Player 2 wins!\n");
  }
}

// Main function
int main() {
  // Play the game
  play_game();

  return 0;
}