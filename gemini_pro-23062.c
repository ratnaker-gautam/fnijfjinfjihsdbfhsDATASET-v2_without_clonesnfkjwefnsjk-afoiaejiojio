//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

int main() {
  int player_x, player_y;
  int level[HEIGHT][WIDTH];
  int i, j;
  char input;

  srand(time(NULL));

  // Generate a random level
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      level[i][j] = rand() % 3;
    }
  }

  // Place the player at a random location
  player_x = rand() % WIDTH;
  player_y = rand() % HEIGHT;

  // Game loop
  while (1) {
    // Draw the level
    for (i = 0; i < HEIGHT; i++) {
      for (j = 0; j < WIDTH; j++) {
        switch (level[i][j]) {
          case 0:
            printf(".");
            break;
          case 1:
            printf("#");
            break;
          case 2:
            printf("*");
            break;
        }
      }
      printf("\n");
    }

    // Draw the player
    printf("Player: (%d, %d)\n", player_x, player_y);

    // Get input from the player
    printf("> ");
    scanf(" %c", &input);

    // Move the player
    switch (input) {
      case 'w':
        player_y--;
        break;
      case 's':
        player_y++;
        break;
      case 'a':
        player_x--;
        break;
      case 'd':
        player_x++;
        break;
      case 'q':
        exit(0);
        break;
    }

    // Check for collisions
    if (level[player_y][player_x] == 1) {
      printf("You hit a wall!\n");
      exit(0);
    }

    if (level[player_y][player_x] == 2) {
      printf("You found a treasure!\n");
      exit(0);
    }
  }

  return 0;
}