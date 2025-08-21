//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

int main(int argc, char **argv) {
  char maze[15][15] = { { 'X' }, { '#' } };
  char route[15][15] = { { 'X' }, { '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.', '.' } };
  int row = 0;
  int col = 0;
  int direction = 0;
  int dist = 0;
  int maze_size = 0;
  int route_size = 0;
  int start_x = 0;
  int start_y = 0;
  int end_x = 0;
  int end_y = 0;

  for (row = 0; row < 15; row++) {
    for (col = 0; col < 15; col++) {
      if (maze[row][col] == 'X') {
        start_x = row;
        start_y = col;
      }
      if (maze[row][col] == '#') {
        end_x = row;
        end_y = col;
      }
    }
  }

  for (row = 0; row < 15; row++) {
    for (col = 0; col < 15; col++) {
      if (maze[row][col] == 'X') {
        maze[row][col] = 'X';
      } else if (maze[row][col] == '#') {
        maze[row][col] = '#';
      }
    }
  }

  for (row = 0; row < 15; row++) {
    for (col = 0; col < 15; col++) {
      if (maze[row][col] == 'X') {
        route[row][col] = 'X';
      } else if (maze[row][col] == '#') {
        route[row][col] = '.';
      }
    }
  }

  maze_size = end_x - start_x + 1;
  route_size = end_x - start_x + 1;

  for (row = start_y + 1; row < end_y; row++) {
    for (col = start_x; col < end_x; col++) {
      if (maze[row][col] == '.') {
        direction = 0;
        dist = 0;
      } else if (maze[row][col] == 'X') {
        direction = 1;
        dist = 1;
      } else if (maze[row][col] == '#') {
        direction = 2;
        dist = 2;
      } else if (maze[row][col] == 'S') {
        direction = 3;
        dist = 3;
      } else if (maze[row][col] == 'W') {
        direction = 4;
        dist = 4;
      } else if (maze[row][col] == 'E') {
        direction = 5;
        dist = 5;
      } else if (maze[row][col] == 'N') {
        direction = 6;
        dist = 6;
      } else if (maze[row][col] == 'NE') {
        direction = 7;
        dist = 7;
      } else if (maze[row][col] == 'SE') {
        direction = 8;
        dist = 8;
      } else if (maze[row][col] == 'SW') {
        direction = 9;
        dist = 9;
      } else if (maze[row][col] == 'NW') {
        direction = 10;
        dist = 10;
      }

      if (dist == 0) {
        route[row][col] = '.';
      } else if (dist == 1) {
        route[row][col] = 'X';
      } else if (dist == 2) {
        route[row][col] = '#';
      } else if (dist == 3) {
        route[row][col] = 'S';
      } else if (dist == 4) {
        route[row][col] = 'W';
      } else if (dist == 5) {
        route[row][col] = 'E';
      } else if (dist == 6) {
        route[row][col] = 'N';
      } else if (dist == 7) {
        route[row][col] = 'NE';
      } else if (dist == 8) {
        route[row][col] = 'SE';
      } else if (dist == 9) {
        route[row][col] = 'SW';
      } else if (dist == 10) {
        route[row][col] = 'NW';
      }
    }
  }

  for (row = start_y + 1; row < end_y; row++) {
    for (col = start_x; col < end_x; col++) {
      if (maze[row][col] == '.') {
        route[row][col] = '.';
      } else if (maze[row][col] == 'X') {
        route[row][col] = 'X';
      } else if (maze[row][col] == '#') {
        route[row][col] = '#';
      } else if (maze[row][col] == 'S') {
        route[row][col] = 'S';
      } else if (maze[row][col] == 'W') {
        route[row][col] = 'W';
      } else if (maze[row][col] == 'E') {
        route[row][col] = 'E';
      } else if (maze[row][col] == 'N') {
        route[row][col] = 'N';
      } else if (maze[row][col] == 'NE') {
        route[row][col] = 'NE';
      } else if (maze[row][col] == 'SE') {
        route[row][col] = 'SE';
      } else if (maze[row][col] == 'SW') {
        route[row][col] = 'SW';
      } else if (maze[row][col] == 'NW') {
        route[row][col] = 'NW';
      }
    }
  }

  for (row = start_y + 1; row < end_y; row++) {
    for (col = start_x; col < end_x; col++) {
      if (maze[row][col] == '.') {
        route[row][col] = '.';
      } else if (maze[row][col] == 'X') {
        route[row][col] = 'X';
      } else if (maze[row][col] == '#') {
        route[row][col] = '#';
      } else if (maze[row][col] == 'S') {
        route[row][col] = 'S';
      } else if (maze[row][col] == 'W') {
        route[row][col] = 'W';
      } else if (maze[row][col] == 'E') {
        route[row][col] = 'E';
      } else if (maze[row][col] == 'N') {
        route[row][col] = 'N';
      } else if (maze[row][col] == 'NE') {
        route[row][col] = 'NE';
      } else if (maze[row][col] == 'SE') {
        route[row][col] = 'SE';
      } else if (maze[row][col] == 'SW') {
        route[row][col] = 'SW';
      } else if (maze[row][col] == 'NW') {
        route[row][col] = 'NW';
      }
    }
  }

  for (row = 0; row < 15; row++) {
    for (col = 0; col < 15; col++) {
      printf("%c", route[row][col]);
    }
    printf("\n");
  }

  return 0;
}