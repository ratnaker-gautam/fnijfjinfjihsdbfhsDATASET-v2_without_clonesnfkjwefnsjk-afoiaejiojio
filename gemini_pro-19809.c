//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The game board
char board[HEIGHT][WIDTH];

// The player's position
int playerX, playerY;

// The goal's position
int goalX, goalY;

// The number of moves the player has made
int moves;

// The game state (0 = playing, 1 = won, 2 = lost)
int gameState;

// Initialize the game board
void initBoard() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      board[y][x] = '.';
    }
  }
}

// Place the player and goal on the board
void placePlayerAndGoal() {
  // Place the player in the center of the board
  playerX = WIDTH / 2;
  playerY = HEIGHT / 2;

  // Place the goal randomly on the board
  do {
    goalX = rand() % WIDTH;
    goalY = rand() % HEIGHT;
  } while (board[goalY][goalX] != '.');

  // Mark the player and goal on the board
  board[playerY][playerX] = 'P';
  board[goalY][goalX] = 'G';
}

// Print the game board
void printBoard() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", board[y][x]);
    }
    printf("\n");
  }
}

// Get the player's move
char getMove() {
  char move;

  // Get the player's input
  printf("Enter your move (w, a, s, d): ");
  scanf(" %c", &move);

  // Return the player's move
  return move;
}

// Make a move
void makeMove(char move) {
  // Update the player's position
  switch (move) {
    case 'w':
      playerY--;
      break;
    case 'a':
      playerX--;
      break;
    case 's':
      playerY++;
      break;
    case 'd':
      playerX++;
      break;
  }

  // Check if the player has won
  if (playerX == goalX && playerY == goalY) {
    gameState = 1;
  }

  // Check if the player has lost
  if (playerX < 0 || playerX >= WIDTH || playerY < 0 || playerY >= HEIGHT) {
    gameState = 2;
  }

  // Update the game board
  board[playerY][playerX] = 'P';
  board[goalY][goalX] = 'G';
}

// Main game loop
int main() {
  // Initialize the game
  initBoard();
  placePlayerAndGoal();

  // Game loop
  while (gameState == 0) {
    // Print the game board
    printBoard();

    // Get the player's move
    char move = getMove();

    // Make the move
    makeMove(move);

    // Increment the number of moves
    moves++;
  }

  // Print the game over message
  if (gameState == 1) {
    printf("You win!\n");
  } else if (gameState == 2) {
    printf("You lose!\n");
  }

  return 0;
}