//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define ROWS 5
#define COLS 5

// Define the player and enemy types
#define PLAYER 'P'
#define ENEMY 'E'
#define EMPTY ' '

// Define the game states
#define PLAYING 1
#define WON 2
#define LOST 3

// Define the movement directions
#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

// Declare the game board
char board[ROWS][COLS];

// Declare the player and enemy positions
int playerRow, playerCol;
int enemyRow, enemyCol;

// Declare the game state
int gameState;

// Function to initialize the game board
void initBoard() {
  // Set all cells to empty
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = EMPTY;
    }
  }

  // Place the player in the center of the board
  playerRow = ROWS / 2;
  playerCol = COLS / 2;
  board[playerRow][playerCol] = PLAYER;

  // Place the enemy in a random location
  srand(time(NULL));
  enemyRow = rand() % ROWS;
  enemyCol = rand() % COLS;
  while (board[enemyRow][enemyCol] != EMPTY) {
    enemyRow = rand() % ROWS;
    enemyCol = rand() % COLS;
  }
  board[enemyRow][enemyCol] = ENEMY;
}

// Function to print the game board
void printBoard() {
  printf("\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// Function to get the player's move
int getPlayerMove() {
  int move;
  printf("Enter your move (1: up, 2: down, 3: left, 4: right): ");
  scanf("%d", &move);
  return move;
}

// Function to move the player
void movePlayer(int move) {
  switch (move) {
    case UP:
      if (playerRow > 0 && board[playerRow - 1][playerCol] == EMPTY) {
        board[playerRow][playerCol] = EMPTY;
        playerRow--;
        board[playerRow][playerCol] = PLAYER;
      }
      break;
    case DOWN:
      if (playerRow < ROWS - 1 && board[playerRow + 1][playerCol] == EMPTY) {
        board[playerRow][playerCol] = EMPTY;
        playerRow++;
        board[playerRow][playerCol] = PLAYER;
      }
      break;
    case LEFT:
      if (playerCol > 0 && board[playerRow][playerCol - 1] == EMPTY) {
        board[playerRow][playerCol] = EMPTY;
        playerCol--;
        board[playerRow][playerCol] = PLAYER;
      }
      break;
    case RIGHT:
      if (playerCol < COLS - 1 && board[playerRow][playerCol + 1] == EMPTY) {
        board[playerRow][playerCol] = EMPTY;
        playerCol++;
        board[playerRow][playerCol] = PLAYER;
      }
      break;
  }
}

// Function to move the enemy
void moveEnemy() {
  int move;
  // Choose a random move
  move = rand() % 4 + 1;

  switch (move) {
    case UP:
      if (enemyRow > 0 && board[enemyRow - 1][enemyCol] == EMPTY) {
        board[enemyRow][enemyCol] = EMPTY;
        enemyRow--;
        board[enemyRow][enemyCol] = ENEMY;
      }
      break;
    case DOWN:
      if (enemyRow < ROWS - 1 && board[enemyRow + 1][enemyCol] == EMPTY) {
        board[enemyRow][enemyCol] = EMPTY;
        enemyRow++;
        board[enemyRow][enemyCol] = ENEMY;
      }
      break;
    case LEFT:
      if (enemyCol > 0 && board[enemyRow][enemyCol - 1] == EMPTY) {
        board[enemyRow][enemyCol] = EMPTY;
        enemyCol--;
        board[enemyRow][enemyCol] = ENEMY;
      }
      break;
    case RIGHT:
      if (enemyCol < COLS - 1 && board[enemyRow][enemyCol + 1] == EMPTY) {
        board[enemyRow][enemyCol] = EMPTY;
        enemyCol++;
        board[enemyRow][enemyCol] = ENEMY;
      }
      break;
  }
}

// Function to check if the player has won
int checkWin() {
  if (playerRow == enemyRow && playerCol == enemyCol) {
    return WON;
  } else {
    return PLAYING;
  }
}

// Function to check if the player has lost
int checkLose() {
  // Check if the player is surrounded by enemies
  if ((playerRow > 0 && board[playerRow - 1][playerCol] == ENEMY) &&
      (playerRow < ROWS - 1 && board[playerRow + 1][playerCol] == ENEMY) &&
      (playerCol > 0 && board[playerRow][playerCol - 1] == ENEMY) &&
      (playerCol < COLS - 1 && board[playerRow][playerCol + 1] == ENEMY)) {
    return LOST;
  } else {
    return PLAYING;
  }
}

// Main game loop
int main() {
  // Initialize the game board
  initBoard();

  // Print the initial game board
  printBoard();

  // While the game is still playing
  while (gameState == PLAYING) {
    // Get the player's move
    int move = getPlayerMove();

    // Move the player
    movePlayer(move);

    // Print the updated game board
    printBoard();

    // Check if the player has won
    gameState = checkWin();

    // If the player has not won, move the enemy
    if (gameState == PLAYING) {
      moveEnemy();

      // Print the updated game board
      printBoard();

      // Check if the player has lost
      gameState = checkLose();
    }
  }

  // Print the final game state
  if (gameState == WON) {
    printf("You win!\n");
  } else if (gameState == LOST) {
    printf("You lose!\n");
  }

  return 0;
}