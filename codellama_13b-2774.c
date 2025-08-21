//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: protected
/*
 * Unique C Procedurally Generated Maze
 *
 * This program generates a maze using a randomized algorithm.
 * The maze is represented as a 2D array, where each element is a cell in the maze.
 * Each cell has a value that represents whether it is a wall or a path.
 * The algorithm starts by initializing the maze with a random starting cell.
 * Then, it repeatedly selects a random cell and adds a path to it if it is not already a path.
 * The algorithm continues until the entire maze is filled with paths.
 * The result is a unique and randomized maze.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define M 10 // maze size
#define N 10 // maze size
#define WALL 1
#define PATH 0

void printMaze(int maze[M][N]) {
  for (int i = 0; i < M; i++) {
    for (int j = 0; j < N; j++) {
      if (maze[i][j] == WALL) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void generateMaze(int maze[M][N]) {
  // initialize maze with a random starting cell
  int x = rand() % M;
  int y = rand() % N;
  maze[x][y] = PATH;

  // iterate until entire maze is filled with paths
  while (1) {
    // select a random cell
    int newX = rand() % M;
    int newY = rand() % N;

    // add a path to the cell if it is not already a path
    if (maze[newX][newY] == WALL) {
      maze[newX][newY] = PATH;
      x = newX;
      y = newY;
    }

    // check if entire maze is filled with paths
    int filled = 1;
    for (int i = 0; i < M; i++) {
      for (int j = 0; j < N; j++) {
        if (maze[i][j] == WALL) {
          filled = 0;
          break;
        }
      }
      if (!filled) break;
    }

    // if entire maze is filled, return
    if (filled) return;
  }
}

int main() {
  srand(time(NULL));

  int maze[M][N];
  generateMaze(maze);

  printMaze(maze);

  return 0;
}