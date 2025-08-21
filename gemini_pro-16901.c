//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

// Define the size of the grid
#define GRID_SIZE 10

// Define the different types of cells
#define CELL_EMPTY 0
#define CELL_WALL 1
#define CELL_PLAYER 2
#define CELL_GOAL 3

// Define the different directions
#define DIR_UP 0
#define DIR_RIGHT 1
#define DIR_DOWN 2
#define DIR_LEFT 3

// Create the grid
int grid[GRID_SIZE][GRID_SIZE];

// Create the player
int player_x = 0;
int player_y = 0;

// Create the goal
int goal_x = GRID_SIZE - 1;
int goal_y = GRID_SIZE - 1;

// Initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = CELL_EMPTY;
    }
  }

  // Add walls around the edges of the grid
  for (int i = 0; i < GRID_SIZE; i++) {
    grid[i][0] = CELL_WALL;
    grid[i][GRID_SIZE - 1] = CELL_WALL;
  }
  for (int j = 0; j < GRID_SIZE; j++) {
    grid[0][j] = CELL_WALL;
    grid[GRID_SIZE - 1][j] = CELL_WALL;
  }

  // Add the player to the grid
  grid[player_x][player_y] = CELL_PLAYER;

  // Add the goal to the grid
  grid[goal_x][goal_y] = CELL_GOAL;
}

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      switch (grid[i][j]) {
        case CELL_EMPTY:
          printf(" ");
          break;
        case CELL_WALL:
          printf("#");
          break;
        case CELL_PLAYER:
          printf("@");
          break;
        case CELL_GOAL:
          printf("G");
          break;
      }
    }
    printf("\n");
  }
}

// Move the player in the specified direction
void move_player(int direction) {
  switch (direction) {
    case DIR_UP:
      if (grid[player_x - 1][player_y] != CELL_WALL) {
        grid[player_x][player_y] = CELL_EMPTY;
        player_x--;
        grid[player_x][player_y] = CELL_PLAYER;
      }
      break;
    case DIR_RIGHT:
      if (grid[player_x][player_y + 1] != CELL_WALL) {
        grid[player_x][player_y] = CELL_EMPTY;
        player_y++;
        grid[player_x][player_y] = CELL_PLAYER;
      }
      break;
    case DIR_DOWN:
      if (grid[player_x + 1][player_y] != CELL_WALL) {
        grid[player_x][player_y] = CELL_EMPTY;
        player_x++;
        grid[player_x][player_y] = CELL_PLAYER;
      }
      break;
    case DIR_LEFT:
      if (grid[player_x][player_y - 1] != CELL_WALL) {
        grid[player_x][player_y] = CELL_EMPTY;
        player_y--;
        grid[player_x][player_y] = CELL_PLAYER;
      }
      break;
  }
}

// Check if the player has reached the goal
int check_win() {
  return player_x == goal_x && player_y == goal_y;
}

// Main game loop
int main() {
  // Initialize the grid
  init_grid();

  // Print the grid
  print_grid();

  // Get the player's input
  int direction;
  while (!check_win()) {
    printf("Enter a direction (0: up, 1: right, 2: down, 3: left): ");
    scanf("%d", &direction);

    // Move the player in the specified direction
    move_player(direction);

    // Print the grid
    print_grid();
  }

  // The player has reached the goal
  printf("You win!\n");

  return 0;
}