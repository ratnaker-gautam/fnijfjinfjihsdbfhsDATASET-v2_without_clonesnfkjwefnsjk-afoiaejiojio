//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define ROOMS 10

typedef struct {
  int x, y;
} point;

typedef struct {
  point p1, p2;
} line;

typedef struct {
  point p;
  int direction;
} walker;

char grid[HEIGHT][WIDTH];
line lines[HEIGHT * WIDTH / 2];
int num_lines = 0;

void generate_maze() {
  int i, j;

  // Initialize the grid
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      grid[i][j] = '#';
    }
  }

  // Create a list of rooms
  point rooms[ROOMS];
  for (i = 0; i < ROOMS; i++) {
    rooms[i].x = rand() % WIDTH;
    rooms[i].y = rand() % HEIGHT;
  }

  // Connect the rooms with lines
  for (i = 0; i < ROOMS - 1; i++) {
    line line;
    line.p1 = rooms[i];
    line.p2 = rooms[i + 1];
    lines[num_lines++] = line;
  }

  // Add some random lines to the maze
  for (i = 0; i < WIDTH * HEIGHT / 10; i++) {
    line line;
    line.p1.x = rand() % WIDTH;
    line.p1.y = rand() % HEIGHT;
    line.p2.x = rand() % WIDTH;
    line.p2.y = rand() % HEIGHT;
    lines[num_lines++] = line;
  }

  // Create a walker and let it roam the maze
  walker walker;
  walker.p.x = rand() % WIDTH;
  walker.p.y = rand() % HEIGHT;
  walker.direction = rand() % 4;

  for (i = 0; i < 10000; i++) {
    // Move the walker in the current direction
    switch (walker.direction) {
      case 0: walker.p.y--; break;
      case 1: walker.p.x++; break;
      case 2: walker.p.y++; break;
      case 3: walker.p.x--; break;
    }

    // If the walker has hit a wall, turn it around
    if (grid[walker.p.y][walker.p.x] == '#') {
      walker.direction = (walker.direction + 2) % 4;
    }

    // If the walker has exited the maze, stop it
    if (walker.p.x < 0 || walker.p.x >= WIDTH || walker.p.y < 0 || walker.p.y >= HEIGHT) {
      break;
    }

    // Mark the walker's current position as open space
    grid[walker.p.y][walker.p.x] = ' ';
  }

  // Print the maze
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  generate_maze();

  return 0;
}