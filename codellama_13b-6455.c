//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: post-apocalyptic
/*
 * PROCEDURALLY GENERATED MAZE
 * IN A POST-APOCALYPTIC STYLE
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50

char maze[HEIGHT][WIDTH];

void generateMaze() {
  // Initialize the maze with walls
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 'X';
    }
  }

  // Generate a random starting point
  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;
  maze[y][x] = ' ';

  // Create a list of possible directions to move
  char directions[] = {'U', 'D', 'L', 'R'};

  // While there are still empty spaces in the maze
  while (1) {
    // Choose a random direction to move
    char direction = directions[rand() % 4];

    // If the chosen direction is valid
    if (direction == 'U' && y > 0 && maze[y - 1][x] == 'X') {
      maze[y - 1][x] = ' ';
      y--;
    } else if (direction == 'D' && y < HEIGHT - 1 && maze[y + 1][x] == 'X') {
      maze[y + 1][x] = ' ';
      y++;
    } else if (direction == 'L' && x > 0 && maze[y][x - 1] == 'X') {
      maze[y][x - 1] = ' ';
      x--;
    } else if (direction == 'R' && x < WIDTH - 1 && maze[y][x + 1] == 'X') {
      maze[y][x + 1] = ' ';
      x++;
    }

    // If the maze is fully generated, break out of the loop
    if (x == WIDTH - 1 && y == HEIGHT - 1) {
      break;
    }
  }
}

int main() {
  srand(time(NULL));
  generateMaze();

  // Print the maze
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }

  return 0;
}