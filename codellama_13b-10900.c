//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: dynamic
#include <stdio.h>
    #include <stdlib.h>
    #include <time.h>

    #define WIDTH 10
    #define HEIGHT 10

    int maze[WIDTH][HEIGHT];

    void generateMaze() {
      for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
          maze[i][j] = 0;
        }
      }

      int x = WIDTH / 2;
      int y = HEIGHT / 2;
      int dx = 1;
      int dy = 0;

      while (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        maze[x][y] = 1;

        int dir = rand() % 4;
        switch (dir) {
          case 0: // up
            dy = -1;
            break;
          case 1: // right
            dx = 1;
            break;
          case 2: // down
            dy = 1;
            break;
          case 3: // left
            dx = -1;
            break;
        }

        x += dx;
        y += dy;
      }
    }

    void printMaze() {
      for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
          if (maze[i][j] == 1) {
            printf(" ");
          } else {
            printf("#");
          }
        }
        printf("\n");
      }
    }

    int main() {
      srand(time(NULL));

      generateMaze();
      printMaze();

      return 0;
    }