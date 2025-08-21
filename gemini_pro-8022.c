//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  Point start;
  Point end;
} Route;

int main() {
  // Initialize the map
  char map[10][10] = {
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'}
  };

  // Initialize the player's position
  Point playerPosition = {0, 0};

  // Initialize the destination
  Point destination = {9, 9};

  // Initialize the route
  Route route;
  route.start = playerPosition;
  route.end = destination;

  // Start the game loop
  while (1) {
    // Display the map
    for (int i = 0; i < 10; i++) {
      for (int j = 0; j < 10; j++) {
        if (i == playerPosition.x && j == playerPosition.y) {
          printf("P");
        } else if (i == destination.x && j == destination.y) {
          printf("D");
        } else {
          printf("%c", map[i][j]);
        }
      }
      printf("\n");
    }

    // Get the player's input
    char input = getchar();

    // Move the player
    switch (input) {
      case 'w':
        playerPosition.x--;
        break;
      case 's':
        playerPosition.x++;
        break;
      case 'a':
        playerPosition.y--;
        break;
      case 'd':
        playerPosition.y++;
        break;
    }

    // Check if the player has reached the destination
    if (playerPosition.x == destination.x && playerPosition.y == destination.y) {
      printf("You have reached your destination.\n");
      break;
    }
  }

  return 0;
}