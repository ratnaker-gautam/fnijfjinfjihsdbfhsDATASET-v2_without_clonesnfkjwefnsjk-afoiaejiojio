//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Map size
#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Player position
int playerX = MAP_WIDTH / 2;
int playerY = MAP_HEIGHT / 2;

// Map tiles
char map[MAP_HEIGHT][MAP_WIDTH];

// Function to generate a new map
void generateMap() {
  // Initialize the map with empty spaces
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      map[i][j] = ' ';
    }
  }

  // Generate random walls
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      if (rand() % 10 == 0) {
        map[i][j] = '#';
      }
    }
  }

  // Place the player in the center of the map
  map[playerY][playerX] = '@';
}

// Function to print the map
void printMap() {
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }
}

// Function to move the player
void movePlayer(char direction) {
  switch (direction) {
    case 'w':
      if (map[playerY - 1][playerX] != '#') {
        playerY--;
      }
      break;
    case 'a':
      if (map[playerY][playerX - 1] != '#') {
        playerX--;
      }
      break;
    case 's':
      if (map[playerY + 1][playerX] != '#') {
        playerY++;
      }
      break;
    case 'd':
      if (map[playerY][playerX + 1] != '#') {
        playerX++;
      }
      break;
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a new map
  generateMap();

  // Print the map
  printMap();

  // Get input from the user
  char input;
  while ((input = getchar()) != 'q') {
    // Move the player
    movePlayer(input);

    // Print the map
    printMap();
  }

  return 0;
}