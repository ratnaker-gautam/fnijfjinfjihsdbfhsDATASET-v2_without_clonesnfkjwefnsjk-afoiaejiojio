//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: shocked
#include <stdio.h>
  #include <stdlib.h>
  #include <time.h>

  #define WIDTH 10
  #define HEIGHT 10

  typedef struct {
    int x, y;
  } Coordinate;

  Coordinate start, end;

  void generate_maze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        maze[i][j] = ' ';
      }
    }

    start.x = rand() % WIDTH;
    start.y = rand() % HEIGHT;
    end.x = rand() % WIDTH;
    end.y = rand() % HEIGHT;

    maze[start.y][start.x] = 'S';
    maze[end.y][end.x] = 'E';

    while (start.x != end.x || start.y != end.y) {
      int direction = rand() % 4;
      if (direction == 0) {
        if (start.y > 0 && maze[start.y - 1][start.x] == ' ') {
          maze[start.y - 1][start.x] = '|';
          start.y--;
        }
      } else if (direction == 1) {
        if (start.y < HEIGHT - 1 && maze[start.y + 1][start.x] == ' ') {
          maze[start.y + 1][start.x] = '|';
          start.y++;
        }
      } else if (direction == 2) {
        if (start.x > 0 && maze[start.y][start.x - 1] == ' ') {
          maze[start.y][start.x - 1] = '-';
          start.x--;
        }
      } else if (direction == 3) {
        if (start.x < WIDTH - 1 && maze[start.y][start.x + 1] == ' ') {
          maze[start.y][start.x + 1] = '-';
          start.x++;
        }
      }
    }
  }

  int main() {
    char maze[HEIGHT][WIDTH];
    generate_maze(maze);

    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        printf("%c", maze[i][j]);
      }
      printf("\n");
    }

    return 0;
  }