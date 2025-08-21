//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The maze grid
int grid[WIDTH][HEIGHT];

// The player's position
int player_x, player_y;

// The exit's position
int exit_x, exit_y;

// Function to generate a random number between min and max
int rand_range(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to initialize the maze grid
void init_maze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = 1; // 1 represents a wall
    }
  }
}

// Function to generate the maze using depth-first search
void generate_maze() {
  // Stack to store visited cells
  int stack[WIDTH * HEIGHT];
  int top = 0;

  // Start at a random cell
  player_x = rand_range(0, WIDTH - 1);
  player_y = rand_range(0, HEIGHT - 1);

  // Mark the starting cell as visited
  grid[player_x][player_y] = 0;

  // Push the starting cell onto the stack
  stack[top++] = player_x | (player_y << 8);

  // While the stack is not empty
  while (top > 0) {
    // Pop a cell from the stack
    int cell = stack[--top];
    int x = cell & 0xFF;
    int y = (cell >> 8) & 0xFF;

    // Get the neighbors of the cell
    int neighbors[4];
    neighbors[0] = x - 1;
    neighbors[1] = x + 1;
    neighbors[2] = y - 1;
    neighbors[3] = y + 1;

    // Shuffle the neighbors to randomize the order in which they are visited
    for (int i = 0; i < 4; i++) {
      int j = rand_range(i, 3);
      int temp = neighbors[i];
      neighbors[i] = neighbors[j];
      neighbors[j] = temp;
    }

    // For each neighbor
    for (int i = 0; i < 4; i++) {
      int nx = neighbors[i];
      int ny = neighbors[i + 1];

      // If the neighbor is within the bounds of the maze and has not been visited
      if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && grid[nx][ny] == 1) {
        // Mark the neighbor as visited
        grid[nx][ny] = 0;

        // Push the neighbor onto the stack
        stack[top++] = nx | (ny << 8);

        // If the neighbor is the exit, set the exit's position
        if (nx == exit_x && ny == exit_y) {
          break;
        }
      }
    }
  }
}

// Function to print the maze
void print_maze() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (grid[i][j] == 1) {
        printf("#"); // Wall
      } else if (i == player_x && j == player_y) {
        printf("P"); // Player
      } else if (i == exit_x && j == exit_y) {
        printf("E"); // Exit
      } else {
        printf(" "); // Floor
      }
    }
    printf("\n");
  }
}

// Function to get the player's input
void get_input() {
  char input;
  scanf(" %c", &input);

  switch (input) {
  case 'w':
    if (grid[player_x][player_y - 1] == 0) {
      player_y--;
    }
    break;
  case 'a':
    if (grid[player_x - 1][player_y] == 0) {
      player_x--;
    }
    break;
  case 's':
    if (grid[player_x][player_y + 1] == 0) {
      player_y++;
    }
    break;
  case 'd':
    if (grid[player_x + 1][player_y] == 0) {
      player_x++;
    }
    break;
  }
}

// Function to check if the player has reached the exit
int check_win() {
  return player_x == exit_x && player_y == exit_y;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the maze
  init_maze();

  // Generate the maze
  generate_maze();

  // Set the exit's position
  exit_x = rand_range(0, WIDTH - 1);
  exit_y = rand_range(0, HEIGHT - 1);

  // Print the maze
  print_maze();

  // Play the game
  while (!check_win()) {
    // Get the player's input
    get_input();

    // Print the maze
    print_maze();
  }

  // Print a message indicating that the player has won
  printf("You win!\n");

  return 0;
}