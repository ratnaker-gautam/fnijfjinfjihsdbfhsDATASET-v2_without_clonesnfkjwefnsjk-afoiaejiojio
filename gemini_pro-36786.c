//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: curious
#include <stdlib.h>
#include <time.h>

// Dimensions of the game world
#define WORLD_WIDTH 80
#define WORLD_HEIGHT 25

// The player's position
int playerX, playerY;

// The world map
char world[WORLD_WIDTH][WORLD_HEIGHT];

// Function to generate a new world
void generateWorld() {
  // Seed the random number generator
  srand(time(NULL));

  // Fill the world with random characters
  for (int x = 0; x < WORLD_WIDTH; x++) {
    for (int y = 0; y < WORLD_HEIGHT; y++) {
      world[x][y] = rand() % 94 + 33;
    }
  }

  // Place the player in the center of the world
  playerX = WORLD_WIDTH / 2;
  playerY = WORLD_HEIGHT / 2;
}

// Function to draw the world
void drawWorld() {
  // Clear the screen
  system("clear");

  // Draw the world
  for (int y = 0; y < WORLD_HEIGHT; y++) {
    for (int x = 0; x < WORLD_WIDTH; x++) {
      printf("%c", world[x][y]);
    }
    printf("\n");
  }

  // Draw the player
  printf("Player: %d, %d\n", playerX, playerY);
}

// Function to get the player's input
char getPlayerInput() {
  char input;
  scanf(" %c", &input);
  return input;
}

// Function to move the player
void movePlayer(char input) {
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

  // Keep the player within the bounds of the world
  if (playerX < 0) playerX = 0;
  if (playerX >= WORLD_WIDTH) playerX = WORLD_WIDTH - 1;
  if (playerY < 0) playerY = 0;
  if (playerY >= WORLD_HEIGHT) playerY = WORLD_HEIGHT - 1;
}

// Function to check for collisions
int checkCollisions() {
  // Check if the player has collided with a wall
  if (world[playerX][playerY] == '#') {
    return 1;
  }

  // Check if the player has collided with a monster
  if (world[playerX][playerY] == 'M') {
    return 2;
  }

  // No collisions
  return 0;
}

int main() {
  // Generate the world
  generateWorld();

  // Draw the world
  drawWorld();

  // Get player input
  char input;

  // Main game loop
  while (1) {
    // Get player input
    input = getPlayerInput();

    // Move the player
    movePlayer(input);

    // Check for collisions
    int collision = checkCollisions();

    // Handle collisions
    switch (collision) {
      case 1:
        printf("You hit a wall.\n");
        break;
      case 2:
        printf("You were slain by a monster.\n");
        return 0;
        break;
    }

    // Draw the world
    drawWorld();
  }

  return 0;
}