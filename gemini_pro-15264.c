//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 28
#define HEIGHT 28

int main() {
  int maze[HEIGHT][WIDTH];
  int pacman_x, pacman_y;
  int score;

  // Initialize the maze
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 0;
    }
  }

  // Create the walls
  for (int i = 0; i < HEIGHT; i++) {
    maze[i][0] = 1;
    maze[i][WIDTH - 1] = 1;
  }

  for (int j = 0; j < WIDTH; j++) {
    maze[0][j] = 1;
    maze[HEIGHT - 1][j] = 1;
  }

  // Create the pacman
  pacman_x = 1;
  pacman_y = 1;

  // Create the ghosts
  int ghost_x[4];
  int ghost_y[4];

  for (int i = 0; i < 4; i++) {
    ghost_x[i] = rand() % (WIDTH - 2) + 1;
    ghost_y[i] = rand() % (HEIGHT - 2) + 1;
  }

  // Main game loop
  while (1) {
    // Clear the screen
    system("clear");

    // Draw the maze
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        if (maze[i][j] == 1) {
          printf("#");
        } else {
          printf(" ");
        }
      }
      printf("\n");
    }

    // Draw the pacman
    printf("Pacman: (%d, %d)\n", pacman_x, pacman_y);
    printf("Score: %d\n", score);

    // Get the user input
    char input;
    scanf(" %c", &input);

    // Move the pacman
    switch (input) {
    case 'w':
      pacman_y--;
      break;
    case 's':
      pacman_y++;
      break;
    case 'a':
      pacman_x--;
      break;
    case 'd':
      pacman_x++;
      break;
    }

    // Check if the pacman has hit a wall
    if (maze[pacman_y][pacman_x] == 1) {
      printf("Game over!\n");
      break;
    }

    // Check if the pacman has eaten a ghost
    for (int i = 0; i < 4; i++) {
      if (pacman_x == ghost_x[i] && pacman_y == ghost_y[i]) {
        score++;
        ghost_x[i] = rand() % (WIDTH - 2) + 1;
        ghost_y[i] = rand() % (HEIGHT - 2) + 1;
      }
    }

    // Move the ghosts
    for (int i = 0; i < 4; i++) {
      int dx = pacman_x - ghost_x[i];
      int dy = pacman_y - ghost_y[i];

      if (abs(dx) > abs(dy)) {
        if (dx > 0) {
          ghost_x[i]++;
        } else {
          ghost_x[i]--;
        }
      } else {
        if (dy > 0) {
          ghost_y[i]++;
        } else {
          ghost_y[i]--;
        }
      }

      // Check if the ghost has hit a wall
      if (maze[ghost_y[i]][ghost_x[i]] == 1) {
        ghost_x[i] = rand() % (WIDTH - 2) + 1;
        ghost_y[i] = rand() % (HEIGHT - 2) + 1;
      }
    }
  }

  return 0;
}