//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

// Define the board size
#define BOARD_SIZE 8

// Define the player types
#define PLAYER1 1
#define PLAYER2 2

// Define the piece types
#define EMPTY 0
#define BLACK 1
#define WHITE 2

// Define the game state
#define PLAYING 0
#define PLAYER1_WIN 1
#define PLAYER2_WIN 2

// Create the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Create the player turn
int player_turn = PLAYER1;

// Create the game state
int game_state = PLAYING;

// Function to initialize the game board
void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (i < 3) {
        board[i][j] = BLACK;
      } else if (i > 4) {
        board[i][j] = WHITE;
      } else {
        board[i][j] = EMPTY;
      }
    }
  }
}

// Function to print the game board
void print_board() {
  printf("  ");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
  }
  printf("\n");

  for (int i = 0; i < BOARD_SIZE; i++) {
    printf("%d ", i);
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == EMPTY) {
        printf("  ");
      } else if (board[i][j] == BLACK) {
        printf("B ");
      } else {
        printf("W ");
      }
    }
    printf("\n");
  }
}

// Function to check if a move is valid
int is_valid_move(int from_row, int from_col, int to_row, int to_col) {
  // Check if the move is within the bounds of the board
  if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE || to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
    return 0;
  }

  // Check if the from and to squares are empty
  if (board[from_row][from_col] == EMPTY || board[to_row][to_col] != EMPTY) {
    return 0;
  }

  // Check if the move is diagonal
  if (abs(from_row - to_row) != 1 || abs(from_col - to_col) != 1) {
    return 0;
  }

  // Check if there is an opponent's piece in between the from and to squares
  if (board[from_row + (to_row - from_row) / 2][from_col + (to_col - from_col) / 2] != player_turn * -1) {
    return 0;
  }

  return 1;
}

// Function to make a move
void make_move(int from_row, int from_col, int to_row, int to_col) {
  // Update the board
  board[to_row][to_col] = board[from_row][from_col];
  board[from_row][from_col] = EMPTY;

  // Update the player turn
  player_turn = player_turn * -1;
}

// Function to check if a player has won
int check_winner() {
  // Check if there are any more moves for either player
  int player1_can_move = 0;
  int player2_can_move = 0;

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == PLAYER1) {
        for (int k = 0; k < BOARD_SIZE; k++) {
          for (int l = 0; l < BOARD_SIZE; l++) {
            if (is_valid_move(i, j, k, l)) {
              player1_can_move = 1;
            }
          }
        }
      } else if (board[i][j] == PLAYER2) {
        for (int k = 0; k < BOARD_SIZE; k++) {
          for (int l = 0; l < BOARD_SIZE; l++) {
            if (is_valid_move(i, j, k, l)) {
              player2_can_move = 1;
            }
          }
        }
      }
    }
  }

  if (!player1_can_move) {
    return PLAYER2_WIN;
  } else if (!player2_can_move) {
    return PLAYER1_WIN;
  } else {
    return PLAYING;
  }
}

// Function to play the game
void play_game() {
  while (game_state == PLAYING) {
    // Print the game board
    print_board();

    // Get the player's move
    int from_row, from_col, to_row, to_col;
    printf("Player %d's turn: ", player_turn);
    scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);

    // Check if the move is valid
    if (!is_valid_move(from_row, from_col, to_row, to_col)) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Make the move
    make_move(from_row, from_col, to_row, to_col);

    // Check if the game is over
    game_state = check_winner();
  }

  // Print the game board
  print_board();

  // Print the winner
  if (game_state == PLAYER1_WIN) {
    printf("Player 1 wins!\n");
  } else if (game_state == PLAYER2_WIN) {
    printf("Player 2 wins!\n");
  } else {
    printf("Draw!\n");
  }
}

int main() {
  // Initialize the game board
  initialize_board();

  // Play the game
  play_game();

  return 0;
}