//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

// The maze is represented as a 2D array of cells.
// Each cell can be either a wall or a passage.
char maze[MAZE_HEIGHT][MAZE_WIDTH];

// The player's position in the maze.
int player_x, player_y;

// The exit's position in the maze.
int exit_x, exit_y;

// Function to initialize the maze.
void init_maze() {
  // Set all cells to walls.
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = '#';
    }
  }

  // Create a passage from the entrance to the exit.
  maze[0][0] = ' ';
  maze[MAZE_HEIGHT - 1][MAZE_WIDTH - 1] = 'E';

  // Set the player's position to the entrance.
  player_x = 0;
  player_y = 0;

  // Set the exit's position.
  exit_x = MAZE_HEIGHT - 1;
  exit_y = MAZE_WIDTH - 1;
}

// Function to print the maze.
void print_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

// Function to move the player in the maze.
void move_player(int dx, int dy) {
  // Check if the player can move in the given direction.
  if (maze[player_y + dy][player_x + dx] == ' ') {
    // Move the player.
    maze[player_y][player_x] = ' ';
    player_x += dx;
    player_y += dy;
    maze[player_y][player_x] = 'P';
  }
}

// Function to check if the player has reached the exit.
int check_exit() {
  return player_x == exit_x && player_y == exit_y;
}

// Main function.
int main() {
  // Initialize the maze.
  init_maze();

  // Print the maze.
  print_maze();

  // Get the player's input.
  while (!check_exit()) {
    char input;
    scanf(" %c", &input);

    // Move the player based on the input.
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

    // Print the maze.
    print_maze();
  }

  // The player has reached the exit.
  printf("Congratulations! You have reached the exit.\n");

  return 0;
}