//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

// The maze
int maze[HEIGHT][WIDTH] = {
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// The player's position
int player_x = 1;
int player_y = 1;

// The goal's position
int goal_x = WIDTH - 2;
int goal_y = HEIGHT - 2;

// The path to the goal
int path[HEIGHT][WIDTH];

// Function to print the maze
void print_maze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (maze[i][j] == 1) {
        printf("#");
      } else if (player_x == j && player_y == i) {
        printf("P");
      } else if (goal_x == j && goal_y == i) {
        printf("G");
      } else if (path[i][j] == 1) {
        printf(".");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

// Function to find the path to the goal
int find_path() {
  // Initialize the path
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      path[i][j] = 0;
    }
  }

  // Start at the player's position
  path[player_y][player_x] = 1;

  // While the goal has not been reached
  while (player_x != goal_x || player_y != goal_y) {
    // Check if the player can move up
    if (player_y > 0 && maze[player_y - 1][player_x] == 0 && path[player_y - 1][player_x] == 0) {
      path[player_y - 1][player_x] = 1;
      player_y--;
    }
    // Check if the player can move down
    else if (player_y < HEIGHT - 1 && maze[player_y + 1][player_x] == 0 && path[player_y + 1][player_x] == 0) {
      path[player_y + 1][player_x] = 1;
      player_y++;
    }
    // Check if the player can move left
    else if (player_x > 0 && maze[player_y][player_x - 1] == 0 && path[player_y][player_x - 1] == 0) {
      path[player_y][player_x - 1] = 1;
      player_x--;
    }
    // Check if the player can move right
    else if (player_x < WIDTH - 1 && maze[player_y][player_x + 1] == 0 && path[player_y][player_x + 1] == 0) {
      path[player_y][player_x + 1] = 1;
      player_x++;
    } else {
      // The player is stuck!
      return 0;
    }
  }

  // The goal has been reached!
  return 1;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the maze
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = rand() % 2;
    }
  }

  // Print the maze
  print_maze();

  // Find the path to the goal
  if (find_path()) {
    // Print the path
    print_maze();
    printf("The path to the goal has been found!\n");
  } else {
    // The player is stuck!
    printf("The player is stuck!\n");
  }

  return 0;
}