//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 8
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player pieces
#define PLAYER_1 'X'
#define PLAYER_2 'O'

// Define the game state
#define GAME_IN_PROGRESS 0
#define PLAYER_1_WINS 1
#define PLAYER_2_WINS 2
#define DRAW 3

// Function to initialize the game board
void init_board() {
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

  do {
    printf("Player %c, enter your move (1-%d): ", player, BOARD_SIZE);
    scanf("%d", &move);
  } while (move < 1 || move > BOARD_SIZE || board[move - 1][0] != ' ');

  return move - 1;
}

// Function to place a piece on the game board
void place_piece(int move, char player) {
  for (int i = BOARD_SIZE - 1; i >= 0; i--) {
    if (board[i][move] == ' ') {
      board[i][move] = player;
      break;
    }
  }
}

// Function to check if a player has won
int check_win(char player) {
  // Check for horizontal win
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == player) {
        count++;
      } else {
        count = 0;
      }

      if (count == BOARD_SIZE) {
        return player == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
      }
    }
  }

  // Check for vertical win
  for (int i = 0; i < BOARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[j][i] == player) {
        count++;
      } else {
        count = 0;
      }

      if (count == BOARD_SIZE) {
        return player == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
      }
    }
  }

  // Check for diagonal win
  int count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][i] == player) {
      count++;
    } else {
      count = 0;
    }

    if (count == BOARD_SIZE) {
      return player == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
    }
  }

  count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][BOARD_SIZE - i - 1] == player) {
      count++;
    } else {
      count = 0;
    }

    if (count == BOARD_SIZE) {
      return player == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
    }
  }

  // Check for draw
  int count_empty = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        count_empty++;
      }
    }
  }

  if (count_empty == 0) {
    return DRAW;
  }

  // No win or draw, game in progress
  return GAME_IN_PROGRESS;
}

// Main game loop
int main() {
  // Initialize the game board
  init_board();

  // Game variables
  char player = PLAYER_1;
  int game_state = GAME_IN_PROGRESS;

  // Game loop
  while (game_state == GAME_IN_PROGRESS) {
    // Print the game board
    print_board();

    // Get the player's move
    int move = get_move(player);

    // Place the piece on the game board
    place_piece(move, player);

    // Check if a player has won
    game_state = check_win(player);

    // Switch players
    player = player == PLAYER_1 ? PLAYER_2 : PLAYER_1;
  }

  // Print the game result
  if (game_state == PLAYER_1_WINS) {
    printf("Player 1 wins!\n");
  } else if (game_state == PLAYER_2_WINS) {
    printf("Player 2 wins!\n");
  } else if (game_state == DRAW) {
    printf("Draw!\n");
  }

  return 0;
}