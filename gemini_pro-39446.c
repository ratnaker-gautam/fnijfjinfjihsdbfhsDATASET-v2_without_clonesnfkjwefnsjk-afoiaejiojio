//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100  // Grid size
#define V 20   // Max vehicle velocity
#define D 10   // Max vehicle density

typedef struct {
  int x, y;  // Coordinates
  int v;     // Velocity
  int d;     // Density
} Cell;

int main() {
  // Seed random number generator
  srand(time(NULL));

  // Create and initialize grid
  Cell grid[N][N];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j].x = i;
      grid[i][j].y = j;
      grid[i][j].v = 0;
      grid[i][j].d = 0;
    }
  }

  // Place vehicles on grid
  for (int i = 0; i < N * N * D / 100; i++) {
    int x = rand() % N;
    int y = rand() % N;
    if (grid[x][y].v == 0) {
      grid[x][y].v = rand() % V + 1;
      grid[x][y].d = 1;
    }
  }

  // Simulate traffic flow
  while (1) {
    // Update vehicle velocities
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
        if (grid[i][j].v > 0) {
          // Check for collisions
          if (grid[i + grid[i][j].v][j].v > 0) {
            grid[i][j].v = 0;
          } else {
            // Update velocity
            grid[i][j].v += rand() % 2 - 1;
            if (grid[i][j].v < 0) grid[i][j].v = 0;
            if (grid[i][j].v > V) grid[i][j].v = V;
          }
        }
      }
    }

    // Update vehicle positions
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
        if (grid[i][j].v > 0) {
          grid[i + grid[i][j].v][j].d += grid[i][j].d;
          grid[i][j].d = 0;
        }
      }
    }

    // Print grid
    for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
        printf("%2d", grid[i][j].d);
      }
      printf("\n");
    }

    // Sleep for a bit
    usleep(100000);
  }

  return 0;
}