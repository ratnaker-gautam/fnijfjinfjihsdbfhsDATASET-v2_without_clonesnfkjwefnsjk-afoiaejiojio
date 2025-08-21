//GEMINI-pro DATASET v1.0 Category: Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Game state
int playerX, playerY;
int ghostX, ghostY;
int score;

// Map
char map[HEIGHT][WIDTH];

// Initialize the game
void initGame() {
  // Set the player position
  playerX = WIDTH / 2;
  playerY = HEIGHT / 2;

  // Set the ghost position
  ghostX = rand() % WIDTH;
  ghostY = rand() % HEIGHT;

  // Set the score
  score = 0;

  // Generate the map
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
        map[i][j] = '#';
      } else {
        map[i][j] = ' ';
      }
    }
  }
}

// Draw the game
void drawGame() {
  // Clear the screen
  system("clear");

  // Draw the map
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }

  // Draw the player
  map[playerY][playerX] = '@';

  // Draw the ghost
  map[ghostY][ghostX] = 'G';

  // Draw the score
  printf("Score: %d\n", score);
}

// Update the game state
void updateGame() {
  // Get the player input
  char input = getchar();

  // Move the player
  switch (input) {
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

  // Move the ghost
  ghostX = rand() % WIDTH;
  ghostY = rand() % HEIGHT;

  // Check for collisions
  if (playerX == ghostX && playerY == ghostY) {
    score++;
  }
}

// Main game loop
int main() {
  // Initialize the game
  initGame();

  // Main game loop
  while (1) {
    // Draw the game
    drawGame();

    // Update the game state
    updateGame();
  }

  return 0;
}