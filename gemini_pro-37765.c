//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 8
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player pieces
#define PLAYER1 'X'
#define PLAYER2 'O'

// Define the game states
#define GAME_IN_PROGRESS 0
#define PLAYER1_WINS 1
#define PLAYER2_WINS 2
#define TIE 3

// Function to initialize the game board
void initializeBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
void printBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Function to get the player's move
int getMove(char player) {
  int move;
  while (1) {
    printf("Player %c, enter your move (1-9): ", player);
    scanf("%d", &move);
    if (move >= 1 && move <= 9 && board[(move - 1) / BOARD_SIZE][(move - 1) % BOARD_SIZE] == ' ') {
      return move;
    } else {
      printf("Invalid move. Please try again.\n");
    }
  }
}

// Function to make a move
void makeMove(char player, int move) {
  board[(move - 1) / BOARD_SIZE][(move - 1) % BOARD_SIZE] = player;
}

// Function to check if the game is over
int checkGameOver() {
  // Check for horizontal wins
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
    }
  }

  // Check for vertical wins
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
      return board[0][j] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
    }
  }

  // Check for diagonal wins
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
  }

  // Check for a tie
  int count = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] != ' ') {
        count++;
      }
    }
  }

  if (count == BOARD_SIZE * BOARD_SIZE) {
    return TIE;
  }

  // The game is still in progress
  return GAME_IN_PROGRESS;
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Initialize the game board
  initializeBoard();

  // Print the game board
  printBoard();

  // Get the player's names
  char player1Name[20];
  char player2Name[20];
  printf("Enter the name of Player 1: ");
  scanf("%s", player1Name);
  printf("Enter the name of Player 2: ");
  scanf("%s", player2Name);

  // Determine which player goes first
  int playerTurn = rand() % 2 + 1;

  // Main game loop
  while (1) {
    // Get the player's move
    int move = getMove(playerTurn == 1 ? PLAYER1 : PLAYER2);

    // Make the move
    makeMove(playerTurn == 1 ? PLAYER1 : PLAYER2, move);

    // Print the game board
    printBoard();

    // Check if the game is over
    int gameOver = checkGameOver();

    // If the game is over, print the winner
    if (gameOver != GAME_IN_PROGRESS) {
      if (gameOver == PLAYER1_WINS) {
        printf("%s wins!\n", player1Name);
      } else if (gameOver == PLAYER2_WINS) {
        printf("%s wins!\n", player2Name);
      } else {
        printf("Tie game!\n");
      }
      break;
    }

    // Switch to the next player's turn
    playerTurn = 3 - playerTurn;
  }

  return 0;
}