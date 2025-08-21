//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Define the game board
char board[WIDTH][HEIGHT];

// Define the player's position
int playerX, playerY;

// Define the goal position
int goalX, goalY;

// Define the number of lives
int lives;

// Define the score
int score;

// Initialize the game board
void initBoard() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      board[i][j] = ' ';
    }
  }
}

// Draw the game board
void drawBoard() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Place the player on the game board
void placePlayer() {
  playerX = WIDTH / 2;
  playerY = HEIGHT / 2;
  board[playerX][playerY] = 'P';
}

// Place the goal on the game board
void placeGoal() {
  goalX = rand() % WIDTH;
  goalY = rand() % HEIGHT;
  board[goalX][goalY] = 'G';
}

// Move the player
void movePlayer(int dx, int dy) {
  // Check if the player is moving off the board
  if (playerX + dx < 0 || playerX + dx >= WIDTH || playerY + dy < 0 || playerY + dy >= HEIGHT) {
    return;
  }

  // Check if the player is moving into a wall
  if (board[playerX + dx][playerY + dy] == '#') {
    return;
  }

  // Move the player
  board[playerX][playerY] = ' ';
  playerX += dx;
  playerY += dy;
  board[playerX][playerY] = 'P';
}

// Check if the player has reached the goal
int checkGoal() {
  if (playerX == goalX && playerY == goalY) {
    return 1;
  } else {
    return 0;
  }
}

// Update the game state
void updateGameState() {
  // Check if the player has reached the goal
  if (checkGoal()) {
    score++;
    placeGoal();
  }

  // Check if the player has lost a life
  if (board[playerX][playerY] == '#') {
    lives--;
  }

  // Check if the player has run out of lives
  if (lives == 0) {
    printf("Game over!\n");
    exit(0);
  }
}

// Main game loop
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game board
  initBoard();

  // Place the player on the game board
  placePlayer();

  // Place the goal on the game board
  placeGoal();

  // Draw the game board
  drawBoard();

  // Main game loop
  while (1) {
    // Get the player's input
    int dx, dy;
    scanf("%d %d", &dx, &dy);

    // Move the player
    movePlayer(dx, dy);

    // Update the game state
    updateGameState();

    // Draw the game board
    drawBoard();
  }

  return 0;
}