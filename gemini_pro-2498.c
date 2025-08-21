//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 10

// The maze is represented as a 2D array of cells.
// Each cell is either a wall or a path.
char maze[MAZE_SIZE][MAZE_SIZE];

// The player's position in the maze.
int player_x, player_y;

// Function to generate a random maze.
void generate_maze() {
  // Initialize the maze with all walls.
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j] = '#';
    }
  }

  // Create a stack to keep track of the cells that have been visited.
  int stack[MAZE_SIZE * MAZE_SIZE];
  int top = 0;

  // Start at a random cell.
  player_x = rand() % MAZE_SIZE;
  player_y = rand() % MAZE_SIZE;

  // Push the starting cell onto the stack.
  stack[top++] = player_x * MAZE_SIZE + player_y;

  // While there are still cells to visit,
  while (top > 0) {
    // Pop the top cell from the stack.
    int cell = stack[--top];

    // Get the x and y coordinates of the cell.
    int x = cell / MAZE_SIZE;
    int y = cell % MAZE_SIZE;

    // If the cell is a wall,
    if (maze[x][y] == '#') {
      // Mark the cell as a path.
      maze[x][y] = ' ';

      // Push the neighboring cells onto the stack.
      if (x > 0) stack[top++] = (x - 1) * MAZE_SIZE + y;
      if (y > 0) stack[top++] = x * MAZE_SIZE + (y - 1);
      if (x < MAZE_SIZE - 1) stack[top++] = (x + 1) * MAZE_SIZE + y;
      if (y < MAZE_SIZE - 1) stack[top++] = x * MAZE_SIZE + (y + 1);
    }
  }
}

// Function to print the maze.
void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

// Function to move the player through the maze.
void move_player(char direction) {
  switch (direction) {
    case 'w':
      if (player_y > 0 && maze[player_x][player_y - 1] == ' ') {
        player_y--;
      }
      break;
    case 'a':
      if (player_x > 0 && maze[player_x - 1][player_y] == ' ') {
        player_x--;
      }
      break;
    case 's':
      if (player_y < MAZE_SIZE - 1 && maze[player_x][player_y + 1] == ' ') {
        player_y++;
      }
      break;
    case 'd':
      if (player_x < MAZE_SIZE - 1 && maze[player_x + 1][player_y] == ' ') {
        player_x++;
      }
      break;
  }
}

// Main function.
int main() {
  // Seed the random number generator.
  srand(time(NULL));

  // Generate the maze.
  generate_maze();

  // Print the maze.
  print_maze();

  // Get the player's input.
  char direction;
  while ((direction = getchar()) != 'q') {
    // Move the player.
    move_player(direction);

    // Print the maze.
    print_maze();
  }

  return 0;
}