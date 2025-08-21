//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Define the board size
#define BOARD_SIZE 8

// Define the player types
#define PLAYER1 'X'
#define PLAYER2 'O'

// Define the game state
#define GAME_IN_PROGRESS 0
#define PLAYER1_WON 1
#define PLAYER2_WON 2
#define DRAW 3

// Create the game board
char board[BOARD_SIZE][BOARD_SIZE];

// Initialize the game state
int game_state = GAME_IN_PROGRESS;

// Function to initialize the game board
void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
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
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to get the player's move
int get_move(char player) {
  int move;

  while (1) {
    printf("Player %c, enter your move (row, column): ", player);
    scanf("%d %d", &move, &move);

    // Check if the move is valid
    if (move < 1 || move > BOARD_SIZE || board[move - 1][move - 1] != ' ') {
      printf("Invalid move. Try again.\n");
    } else {
      break;
    }
  }

  return move;
}

// Function to make a move on the game board
void make_move(char player, int move) {
  board[move - 1][move - 1] = player;
}

// Function to check if a player has won
int check_for_win(char player) {
  // Check for horizontal wins
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == player) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return player == PLAYER1 ? PLAYER1_WON : PLAYER2_WON;
    }
  }

  // Check for vertical wins
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[j][i] == player) {
        count++;
      }
    }
    if (count == BOARD_SIZE) {
      return player == PLAYER1 ? PLAYER1_WON : PLAYER2_WON;
    }
  }

  // Check for diagonal wins
  int count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][i] == player) {
      count++;
    }
  }
  if (count == BOARD_SIZE) {
    return player == PLAYER1 ? PLAYER1_WON : PLAYER2_WON;
  }

  count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][BOARD_SIZE - 1 - i] == player) {
      count++;
    }
  }
  if (count == BOARD_SIZE) {
    return player == PLAYER1 ? PLAYER1_WON : PLAYER2_WON;
  }

  return GAME_IN_PROGRESS;
}

// Function to check if the game is a draw
int check_for_draw() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        return GAME_IN_PROGRESS;
      }
    }
  }

  return DRAW;
}

int main() {
  // Initialize the game board
  initialize_board();

  // Print the game board
  print_board();

  // While the game is in progress, get moves from the players and check for a winner or draw
  while (game_state == GAME_IN_PROGRESS) {
    // Get the move from player 1
    int move1 = get_move(PLAYER1);

    // Make the move on the game board
    make_move(PLAYER1, move1);

    // Check for a winner or draw
    game_state = check_for_win(PLAYER1);
    if (game_state != GAME_IN_PROGRESS) {
      break;
    }

    // Print the game board
    print_board();

    // Get the move from player 2
    int move2 = get_move(PLAYER2);

    // Make the move on the game board
    make_move(PLAYER2, move2);

    // Check for a winner or draw
    game_state = check_for_win(PLAYER2);
    if (game_state != GAME_IN_PROGRESS) {
      break;
    }

    // Print the game board
    print_board();
  }

  // Print the game result
  if (game_state == PLAYER1_WON) {
    printf("Player 1 wins!\n");
  } else if (game_state == PLAYER2_WON) {
    printf("Player 2 wins!\n");
  } else if (game_state == DRAW) {
    printf("Draw!\n");
  }

  return 0;
}