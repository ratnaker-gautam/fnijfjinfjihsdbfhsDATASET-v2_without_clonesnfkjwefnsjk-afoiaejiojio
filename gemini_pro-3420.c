//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

char map[MAP_HEIGHT][MAP_WIDTH];

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the map
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) {
        map[i][j] = '#';
      } else {
        map[i][j] = ' ';
      }
    }
  }

  // Place Pac-Man in the center of the map
  int pac_man_x = MAP_WIDTH / 2;
  int pac_man_y = MAP_HEIGHT / 2;
  map[pac_man_y][pac_man_x] = 'P';

  // Place the ghosts in random locations
  int num_ghosts = 4;
  int ghost_x[num_ghosts];
  int ghost_y[num_ghosts];
  for (int i = 0; i < num_ghosts; i++) {
    ghost_x[i] = rand() % (MAP_WIDTH - 2) + 1;
    ghost_y[i] = rand() % (MAP_HEIGHT - 2) + 1;
    map[ghost_y[i]][ghost_x[i]] = 'G';
  }

  // Game loop
  while (1) {
    // Get the player's input
    char input;
    scanf(" %c", &input);

    // Update Pac-Man's position
    switch (input) {
      case 'w':
        pac_man_y--;
        break;
      case 's':
        pac_man_y++;
        break;
      case 'a':
        pac_man_x--;
        break;
      case 'd':
        pac_man_x++;
        break;
    }

    // Check if Pac-Man has hit a wall
    if (map[pac_man_y][pac_man_x] == '#') {
      pac_man_x = MAP_WIDTH / 2;
      pac_man_y = MAP_HEIGHT / 2;
    }

    // Check if Pac-Man has eaten a ghost
    for (int i = 0; i < num_ghosts; i++) {
      if (pac_man_x == ghost_x[i] && pac_man_y == ghost_y[i]) {
        ghost_x[i] = rand() % (MAP_WIDTH - 2) + 1;
        ghost_y[i] = rand() % (MAP_HEIGHT - 2) + 1;
        map[ghost_y[i]][ghost_x[i]] = 'G';
      }
    }

    // Update the ghosts' positions
    for (int i = 0; i < num_ghosts; i++) {
      int dx = pac_man_x - ghost_x[i];
      int dy = pac_man_y - ghost_y[i];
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

      // Check if a ghost has hit a wall
      if (map[ghost_y[i]][ghost_x[i]] == '#') {
        ghost_x[i] = rand() % (MAP_WIDTH - 2) + 1;
        ghost_y[i] = rand() % (MAP_HEIGHT - 2) + 1;
        map[ghost_y[i]][ghost_x[i]] = 'G';
      }
    }

    // Draw the map
    for (int i = 0; i < MAP_HEIGHT; i++) {
      for (int j = 0; j < MAP_WIDTH; j++) {
        printf("%c", map[i][j]);
      }
      printf("\n");
    }
  }

  return 0;
}