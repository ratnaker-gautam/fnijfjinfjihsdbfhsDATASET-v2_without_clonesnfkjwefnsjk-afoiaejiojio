//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// The maze
char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
  {"####################"},
  {"#                  #"},
  {"#                  #"},
  {"#                  #"},
  {"#                  #"},
  {"#                  #"},
  {"#                  #"},
  {"#                  #"},
  {"#                  #"},
  {"####################"}
};

// The player's position
int player_x = 1;
int player_y = 1;

// The goal's position
int goal_x = 8;
int goal_y = 8;

// Function to print the maze
void print_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

// Function to move the player
void move_player(int dx, int dy) {
  if (maze[player_y + dy][player_x + dx] != '#') {
    player_x += dx;
    player_y += dy;
  }
}

// Function to find the path to the goal
int find_path() {
  // Create a queue to store the possible paths
  int queue[MAZE_HEIGHT * MAZE_WIDTH][2];
  int head = 0;
  int tail = 0;

  // Add the starting position to the queue
  queue[tail][0] = player_x;
  queue[tail++][1] = player_y;

  // While the queue is not empty
  while (head < tail) {
    // Get the next position from the queue
    int x = queue[head][0];
    int y = queue[head++][1];

    // If the current position is the goal
    if (x == goal_x && y == goal_y) {
      return 1;
    }

    // If the current position is not a wall
    if (maze[y][x] != '#') {
      // Add the possible next positions to the queue
      if (maze[y - 1][x] != '#') {
        queue[tail][0] = x;
        queue[tail++][1] = y - 1;
      }
      if (maze[y + 1][x] != '#') {
        queue[tail][0] = x;
        queue[tail++][1] = y + 1;
      }
      if (maze[y][x - 1] != '#') {
        queue[tail][0] = x - 1;
        queue[tail++][1] = y;
      }
      if (maze[y][x + 1] != '#') {
        queue[tail][0] = x + 1;
        queue[tail++][1] = y;
      }
    }
  }

  // If the queue is empty and the goal has not been reached
  return 0;
}

int main() {
  // Print the maze
  print_maze();

  // While the player has not reached the goal
  while (!find_path()) {
    // Get the player's input
    char input;
    printf("Enter a move (w, a, s, d): ");
    scanf(" %c", &input);

    // Move the player based on the input
    switch (input) {
      case 'w':
        move_player(0, -1);
        break;
      case 'a':
        move_player(-1, 0);
        break;
      case 's':
        move_player(0, 1);
        break;
      case 'd':
        move_player(1, 0);
        break;
    }

    // Print the maze
    print_maze();
  }

  // The player has reached the goal
  printf("You have reached the goal!\n");

  return 0;
}