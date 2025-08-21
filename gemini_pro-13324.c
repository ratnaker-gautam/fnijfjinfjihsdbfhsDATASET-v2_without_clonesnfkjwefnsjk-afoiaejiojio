//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the table size
#define TABLE_SIZE 8

// Define the player states
#define PLAYER_1 1
#define PLAYER_2 2

// Define the game states
#define GAME_IN_PROGRESS 0
#define PLAYER_1_WINS 1
#define PLAYER_2_WINS 2

// Define the board representation
char board[TABLE_SIZE][TABLE_SIZE];

// Initialize the board
void initializeBoard() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

// Print the board
void printBoard() {
  printf("  ");
  for (int i = 0; i < TABLE_SIZE; i++) {
    printf("%d ", i + 1);
  }
  printf("\n");
  for (int i = 0; i < TABLE_SIZE; i++) {
    printf("%d ", i + 1);
    for (int j = 0; j < TABLE_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Get the player's move
int getPlayerMove(int player) {
  int move;
  do {
    printf("Player %d, enter your move (1-%d): ", player, TABLE_SIZE);
    scanf("%d", &move);
  } while (move < 1 || move > TABLE_SIZE);
  return move - 1;
}

// Place the player's piece on the board
void placePiece(int player, int move) {
  for (int i = TABLE_SIZE - 1; i >= 0; i--) {
    if (board[i][move] == ' ') {
      board[i][move] = player == PLAYER_1 ? 'X' : 'O';
      break;
    }
  }
}

// Check if the player has won
int checkWinner(int player) {
  // Check for horizontal wins
  for (int i = 0; i < TABLE_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < TABLE_SIZE; j++) {
      if (board[i][j] == (player == PLAYER_1 ? 'X' : 'O')) {
        count++;
      } else {
        count = 0;
      }
      if (count == TABLE_SIZE) {
        return player == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
      }
    }
  }

  // Check for vertical wins
  for (int j = 0; j < TABLE_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < TABLE_SIZE; i++) {
      if (board[i][j] == (player == PLAYER_1 ? 'X' : 'O')) {
        count++;
      } else {
        count = 0;
      }
      if (count == TABLE_SIZE) {
        return player == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
      }
    }
  }

  // Check for diagonal wins
  int count = 0;
  for (int i = 0; i < TABLE_SIZE; i++) {
    if (board[i][i] == (player == PLAYER_1 ? 'X' : 'O')) {
      count++;
    }
  }
  if (count == TABLE_SIZE) {
    return player == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
  }

  count = 0;
  for (int i = 0; i < TABLE_SIZE; i++) {
    if (board[i][TABLE_SIZE - i - 1] == (player == PLAYER_1 ? 'X' : 'O')) {
      count++;
    }
  }
  if (count == TABLE_SIZE) {
    return player == PLAYER_1 ? PLAYER_1_WINS : PLAYER_2_WINS;
  }

  // No winner yet
  return GAME_IN_PROGRESS;
}

// Play the game
void playGame() {
  int player = PLAYER_1;
  int state = GAME_IN_PROGRESS;

  while (state == GAME_IN_PROGRESS) {
    printBoard();
    int move = getPlayerMove(player);
    placePiece(player, move);
    state = checkWinner(player);
    player = player == PLAYER_1 ? PLAYER_2 : PLAYER_1;
  }

  printBoard();
  if (state == PLAYER_1_WINS) {
    printf("Player 1 wins!\n");
  } else if (state == PLAYER_2_WINS) {
    printf("Player 2 wins!\n");
  } else {
    printf("Tie!\n");
  }
}

int main() {
  srand(time(NULL));
  initializeBoard();
  playGame();
  return 0;
}