//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: medieval
/*
 * A procedurally generated maze in a medieval style
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAZE_SIZE 20
#define MAZE_WALL_CHAR '#'
#define MAZE_FLOOR_CHAR ' '

void generate_maze(char maze[MAZE_SIZE][MAZE_SIZE]) {
  // Initialize the maze with a solid wall
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j] = MAZE_WALL_CHAR;
    }
  }

  // Generate a random path
  int path[MAZE_SIZE][2];
  int path_length = 0;
  int current_x = rand() % MAZE_SIZE;
  int current_y = rand() % MAZE_SIZE;
  while (path_length < MAZE_SIZE * MAZE_SIZE) {
    int direction = rand() % 4;
    switch (direction) {
      case 0:
        if (current_x > 0 && maze[current_x - 1][current_y] == MAZE_WALL_CHAR) {
          path[path_length][0] = current_x - 1;
          path[path_length][1] = current_y;
          path_length++;
          maze[current_x - 1][current_y] = MAZE_FLOOR_CHAR;
          current_x--;
        }
        break;
      case 1:
        if (current_x < MAZE_SIZE - 1 && maze[current_x + 1][current_y] == MAZE_WALL_CHAR) {
          path[path_length][0] = current_x + 1;
          path[path_length][1] = current_y;
          path_length++;
          maze[current_x + 1][current_y] = MAZE_FLOOR_CHAR;
          current_x++;
        }
        break;
      case 2:
        if (current_y > 0 && maze[current_x][current_y - 1] == MAZE_WALL_CHAR) {
          path[path_length][0] = current_x;
          path[path_length][1] = current_y - 1;
          path_length++;
          maze[current_x][current_y - 1] = MAZE_FLOOR_CHAR;
          current_y--;
        }
        break;
      case 3:
        if (current_y < MAZE_SIZE - 1 && maze[current_x][current_y + 1] == MAZE_WALL_CHAR) {
          path[path_length][0] = current_x;
          path[path_length][1] = current_y + 1;
          path_length++;
          maze[current_x][current_y + 1] = MAZE_FLOOR_CHAR;
          current_y++;
        }
        break;
    }
  }

  // Add a starting and ending point
  maze[0][0] = MAZE_FLOOR_CHAR;
  maze[MAZE_SIZE - 1][MAZE_SIZE - 1] = MAZE_FLOOR_CHAR;
}

int main() {
  char maze[MAZE_SIZE][MAZE_SIZE];
  generate_maze(maze);

  // Print the maze
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }

  return 0;
}