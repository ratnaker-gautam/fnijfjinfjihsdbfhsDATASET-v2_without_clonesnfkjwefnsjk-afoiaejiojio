//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

// Define the number of players and the size of the board
#define NUM_PLAYERS 2
#define BOARD_SIZE 8

// Define the different types of moves
#define MOVE_UP 1
#define MOVE_DOWN 2
#define MOVE_LEFT 3
#define MOVE_RIGHT 4

// Define the different types of pieces
#define PIECE_EMPTY 0
#define PIECE_PLAYER1 1
#define PIECE_PLAYER2 2

// Define the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Define the player's positions
int player1_x = 0, player1_y = 0;
int player2_x = BOARD_SIZE - 1, player2_y = BOARD_SIZE - 1;

// Define the game state
int game_state = 0; // 0 = ongoing, 1 = player 1 wins, 2 = player 2 wins

// Function to print the game board
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      switch (board[i][j]) {
      case PIECE_EMPTY:
        printf(" ");
        break;
      case PIECE_PLAYER1:
        printf("X");
        break;
      case PIECE_PLAYER2:
        printf("O");
        break;
      }
    }
    printf("\n");
  }
}

// Function to check if a move is valid
int is_valid_move(int player, int move) {
  int new_x, new_y;

  // Get the new position of the piece
  switch (move) {
  case MOVE_UP:
    new_x = player1_x - 1;
    new_y = player1_y;
    break;
  case MOVE_DOWN:
    new_x = player1_x + 1;
    new_y = player1_y;
    break;
  case MOVE_LEFT:
    new_x = player1_x;
    new_y = player1_y - 1;
    break;
  case MOVE_RIGHT:
    new_x = player1_x;
    new_y = player1_y + 1;
    break;
  }

  // Check if the new position is within the bounds of the board
  if (new_x < 0 || new_x >= BOARD_SIZE || new_y < 0 || new_y >= BOARD_SIZE) {
    return 0;
  }

  // Check if the new position is empty
  if (board[new_x][new_y] != PIECE_EMPTY) {
    return 0;
  }

  // The move is valid
  return 1;
}

// Function to make a move
void make_move(int player, int move) {
  int new_x, new_y;

  // Get the new position of the piece
  switch (move) {
  case MOVE_UP:
    new_x = player1_x - 1;
    new_y = player1_y;
    break;
  case MOVE_DOWN:
    new_x = player1_x + 1;
    new_y = player1_y;
    break;
  case MOVE_LEFT:
    new_x = player1_x;
    new_y = player1_y - 1;
    break;
  case MOVE_RIGHT:
    new_x = player1_x;
    new_y = player1_y + 1;
    break;
  }

  // Move the piece to the new position
  board[new_x][new_y] = player;

  // Update the player's position
  player1_x = new_x;
  player1_y = new_y;
}

// Function to check if a player has won
int check_win(int player) {
  int count = 0;

  // Check if the player has four pieces in a row horizontally
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == player) {
        count++;
      } else {
        count = 0;
      }
      if (count == 4) {
        return 1;
      }
    }
    count = 0;
  }

  // Check if the player has four pieces in a row vertically
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[j][i] == player) {
        count++;
      } else {
        count = 0;
      }
      if (count == 4) {
        return 1;
      }
    }
    count = 0;
  }

  // Check if the player has four pieces in a row diagonally
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == player && board[i + 1][j + 1] == player && board[i + 2][j + 2] == player && board[i + 3][j + 3] == player) {
        return 1;
      }
      if (board[i + 3][j] == player && board[i + 2][j + 1] == player && board[i + 1][j + 2] == player && board[i][j + 3] == player) {
        return 1;
      }
    }
  }

  // The player has not won
  return 0;
}

// Function to start the game
void start_game() {
  // Initialize the game board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = PIECE_EMPTY;
    }
  }

  // Place the players on the board
  player1_x = 0;
  player1_y = 0;
  player2_x = BOARD_SIZE - 1;
  player2_y = BOARD_SIZE - 1;

  // Set the game state to ongoing
  game_state = 0;
}

// Main function
int main() {
  int player = PIECE_PLAYER1; // Player 1 starts the game
  int move;

  // Start the game
  start_game();

  // Game loop
  while (game_state == 0) {
    // Print the game board
    print_board();

    // Get the player's move
    printf("Player %d, enter your move (1 = up, 2 = down, 3 = left, 4 = right): ", player);
    scanf("%d", &move);

    // Check if the move is valid
    if (!is_valid_move(player, move)) {
      printf("Invalid move. Please try again.\n");
      continue;
    }

    // Make the move
    make_move(player, move);

    // Check if the player has won
    if (check_win(player)) {
      // The player has won
      game_state = player;
    }

    // Switch to the other player
    player = player == PIECE_PLAYER1 ? PIECE_PLAYER2 : PIECE_PLAYER1;
  }

  // Print the game board
  print_board();

  // Print the winner
  if (game_state == PIECE_PLAYER1) {
    printf("Player 1 wins!\n");
  } else {
    printf("Player 2 wins!\n");
  }

  return 0;
}