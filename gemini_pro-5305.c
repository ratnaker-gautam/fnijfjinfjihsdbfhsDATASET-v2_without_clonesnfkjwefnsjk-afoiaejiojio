//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_SIZE 10

typedef struct {
  int x, y;
} Point;

typedef struct {
  char maze[MAZE_SIZE][MAZE_SIZE];
  Point start, end;
} Maze;

Maze maze;

int is_valid_move(int x, int y) {
  return (x >= 0 && x < MAZE_SIZE) && (y >= 0 && y < MAZE_SIZE) && maze.maze[x][y] != '#';
}

void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%c", maze.maze[i][j]);
    }
    printf("\n");
  }
}

int find_path(int x, int y) {
  if (!is_valid_move(x, y)) {
    return 0;
  }
  if (x == maze.end.x && y == maze.end.y) {
    return 1;
  }

  maze.maze[x][y] = '*';

  if (find_path(x + 1, y) || find_path(x - 1, y) || find_path(x, y + 1) || find_path(x, y - 1)) {
    return 1;
  }

  maze.maze[x][y] = '.';

  return 0;
}

int main() {
  strcpy(maze.maze[0], "#########");
  strcpy(maze.maze[1], "#......##");
  strcpy(maze.maze[2], "##..#..##");
  strcpy(maze.maze[3], "#..#...##");
  strcpy(maze.maze[4], "##..##..#");
  strcpy(maze.maze[5], "#..#.#..#");
  strcpy(maze.maze[6], "##..##..#");
  strcpy(maze.maze[7], "#..#...##");
  strcpy(maze.maze[8], "##..#..##");
  strcpy(maze.maze[9], "#########");

  maze.start.x = 1;
  maze.start.y = 1;
  maze.end.x = 8;
  maze.end.y = 8;

  print_maze();

  if (find_path(maze.start.x, maze.start.y)) {
    printf("Path found!\n");
  } else {
    printf("No path found.\n");
  }

  return 0;
}