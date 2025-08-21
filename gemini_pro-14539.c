//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 8
char board[BOARD_SIZE][BOARD_SIZE];

// Define the player pieces
#define PLAYER1_PIECE 'X'
#define PLAYER2_PIECE 'O'

// Define the game state
#define GAME_STATE_PLAYING 0
#define GAME_STATE_PLAYER1_WIN 1
#define GAME_STATE_PLAYER2_WIN 2
#define GAME_STATE_TIE 3

// Function to initialize the game board
void initBoard() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

// Function to print the game board
void printBoard() {
  printf("   ");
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

// Function to get a valid move from the player
int getMove(char player) {
  int move;

  while (1) {
    printf("Player %c, enter your move (1-%d): ", player, BOARD_SIZE);
    scanf("%d", &move);

    // Check if the move is valid
    if (move < 1 || move > BOARD_SIZE || board[move - 1][move - 1] != ' ') {
      printf("Invalid move. Please try again.\n");
    } else {
      break;
    }
  }

  return move - 1;
}

// Function to check if the game is over
int checkGameOver() {
  // Check for a win in each row
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0] == PLAYER1_PIECE ? GAME_STATE_PLAYER1_WIN : GAME_STATE_PLAYER2_WIN;
    }
  }

  // Check for a win in each column
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return board[0][i] == PLAYER1_PIECE ? GAME_STATE_PLAYER1_WIN : GAME_STATE_PLAYER2_WIN;
    }
  }

  // Check for a win in the main diagonal
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0] == PLAYER1_PIECE ? GAME_STATE_PLAYER1_WIN : GAME_STATE_PLAYER2_WIN;
  }

  // Check for a win in the other diagonal
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2] == PLAYER1_PIECE ? GAME_STATE_PLAYER1_WIN : GAME_STATE_PLAYER2_WIN;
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
    return GAME_STATE_TIE;
  }

  // No winner yet
  return GAME_STATE_PLAYING;
}

// Main game loop
int main() {
  // Initialize the game board
  initBoard();

  // Print the game board
  printBoard();

  // Game loop
  int gameOver = 0;
  char player = PLAYER1_PIECE;
  while (!gameOver) {
    // Get a move from the player
    int move = getMove(player);

    // Place the player's piece on the board
    board[move / BOARD_SIZE][move % BOARD_SIZE] = player;

    // Print the game board
    printBoard();

    // Check if the game is over
    gameOver = checkGameOver();

    // Switch to the other player
    player = player == PLAYER1_PIECE ? PLAYER2_PIECE : PLAYER1_PIECE;
  }

  // Print the game result
  switch (gameOver) {
    case GAME_STATE_PLAYER1_WIN:
      printf("Player 1 wins!\n");
      break;
    case GAME_STATE_PLAYER2_WIN:
      printf("Player 2 wins!\n");
      break;
    case GAME_STATE_TIE:
      printf("Tie game!\n");
      break;
  }

  return 0;
}