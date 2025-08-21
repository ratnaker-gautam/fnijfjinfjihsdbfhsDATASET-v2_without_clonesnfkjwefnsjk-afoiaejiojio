//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the player's starting position
#define PLAYER_START_X 0
#define PLAYER_START_Y 0

// Define the exit's position
#define EXIT_X 9
#define EXIT_Y 9

// Define the number of enemies
#define NUM_ENEMIES 5

// Define the enemy's starting positions
int enemy_positions[NUM_ENEMIES][2] = {
  {1, 1},
  {3, 3},
  {5, 5},
  {7, 7},
  {9, 9}
};

// Define the player's position
int player_x = PLAYER_START_X;
int player_y = PLAYER_START_Y;

// Define the grid
char grid[GRID_SIZE][GRID_SIZE];

// Define the game state
enum game_state {
  GAME_STATE_PLAYING,
  GAME_STATE_WON,
  GAME_STATE_LOST
};

// Initialize the grid
void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = ' ';
    }
  }

  // Place the player in the starting position
  grid[player_x][player_y] = '@';

  // Place the exit in the exit position
  grid[EXIT_X][EXIT_Y] = 'X';

  // Place the enemies in their starting positions
  for (int i = 0; i < NUM_ENEMIES; i++) {
    grid[enemy_positions[i][0]][enemy_positions[i][1]] = 'E';
  }
}

// Print the grid
void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

// Move the player
void move_player(int dx, int dy) {
  // Check if the player is trying to move off the grid
  if (player_x + dx < 0 || player_x + dx >= GRID_SIZE || player_y + dy < 0 || player_y + dy >= GRID_SIZE) {
    return;
  }

  // Check if the player is trying to move into an enemy
  if (grid[player_x + dx][player_y + dy] == 'E') {
    return;
  }

  // Move the player
  grid[player_x][player_y] = ' ';
  player_x += dx;
  player_y += dy;
  grid[player_x][player_y] = '@';
}

// Check if the player has won
int check_win() {
  return player_x == EXIT_X && player_y == EXIT_Y;
}

// Check if the player has lost
int check_lost() {
  for (int i = 0; i < NUM_ENEMIES; i++) {
    if (player_x == enemy_positions[i][0] && player_y == enemy_positions[i][1]) {
      return 1;
    }
  }

  return 0;
}

// Main game loop
int main() {
  // Initialize the grid
  init_grid();

  // Print the grid
  print_grid();

  // Main game loop
  while (1) {
    // Get the player's input
    char input = getchar();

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

    // Print the grid
    print_grid();

    // Check if the player has won
    if (check_win()) {
      printf("You win!\n");
      break;
    }

    // Check if the player has lost
    if (check_lost()) {
      printf("You lose!\n");
      break;
    }
  }

  return 0;
}