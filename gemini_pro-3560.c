//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Size of the maze
#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

// The maze itself
int maze[MAZE_HEIGHT][MAZE_WIDTH];

// The player's position
int player_x = 1;
int player_y = 1;

// The exit's position
int exit_x = MAZE_WIDTH - 2;
int exit_y = MAZE_HEIGHT - 2;

// Function to print the maze
void print_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      if (i == player_y && j == player_x) {
        printf("@");  // The player
      } else if (i == exit_y && j == exit_x) {
        printf("X");  // The exit
      } else if (maze[i][j] == 1) {
        printf("#");  // A wall
      } else {
        printf(" ");  // An open space
      }
    }
    printf("\n");
  }
}

// Function to generate a random maze
void generate_maze() {
  // Initialize the maze to all walls
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  // Create a stack to store the cells that we have visited
  int stack[MAZE_HEIGHT * MAZE_WIDTH];
  int stack_size = 0;

  // Start at the entrance
  stack[stack_size++] = player_x + player_y * MAZE_WIDTH;

  // While the stack is not empty
  while (stack_size > 0) {
    // Pop a cell from the stack
    int cell = stack[--stack_size];

    // Get the coordinates of the cell
    int x = cell % MAZE_WIDTH;
    int y = cell / MAZE_WIDTH;

    // Mark the cell as visited
    maze[y][x] = 0;

    // Get the neighbors of the cell
    int neighbors[4];
    neighbors[0] = x - 1 + y * MAZE_WIDTH;  // Left
    neighbors[1] = x + 1 + y * MAZE_WIDTH;  // Right
    neighbors[2] = x + (y - 1) * MAZE_WIDTH;  // Up
    neighbors[3] = x + (y + 1) * MAZE_WIDTH;  // Down

    // Shuffle the neighbors
    for (int i = 0; i < 4; i++) {
      int r = rand() % 4;
      int temp = neighbors[i];
      neighbors[i] = neighbors[r];
      neighbors[r] = temp;
    }

    // For each neighbor
    for (int i = 0; i < 4; i++) {
      // If the neighbor is unvisited
      if (maze[neighbors[i] / MAZE_WIDTH][neighbors[i] % MAZE_WIDTH] == 1) {
        // Push the neighbor onto the stack
        stack[stack_size++] = neighbors[i];
      }
    }
  }
}

// Function to get the player's input
int get_input() {
  char input;
  scanf(" %c", &input);
  return input;
}

// Function to move the player
void move_player(int input) {
  switch (input) {
    case 'w':
      if (maze[player_y - 1][player_x] == 0) {
        player_y--;
      }
      break;
    case 'a':
      if (maze[player_y][player_x - 1] == 0) {
        player_x--;
      }
      break;
    case 's':
      if (maze[player_y + 1][player_x] == 0) {
        player_y++;
      }
      break;
    case 'd':
      if (maze[player_y][player_x + 1] == 0) {
        player_x++;
      }
      break;
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the maze
  generate_maze();

  // Print the maze
  print_maze();

  // While the player has not reached the exit
  while (player_x != exit_x || player_y != exit_y) {
    // Get the player's input
    int input = get_input();

    // Move the player
    move_player(input);

    // Print the maze
    print_maze();
  }

  // The player has reached the exit
  printf("Congratulations! You have reached the exit.\n");

  return 0;
}