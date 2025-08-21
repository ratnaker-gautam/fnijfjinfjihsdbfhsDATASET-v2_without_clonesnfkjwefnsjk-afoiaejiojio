//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the map dimensions
#define MAP_WIDTH 80
#define MAP_HEIGHT 24

// Define the player character
#define PLAYER_CHAR '@'

// Define the wall character
#define WALL_CHAR '#'

// Define the goal character
#define GOAL_CHAR '$'

// Define the empty space character
#define EMPTY_CHAR ' '

// Create the map
char map[MAP_HEIGHT][MAP_WIDTH];

// Create the player's position
int player_x, player_y;

// Create the goal's position
int goal_x, goal_y;

// Initialize the game
void init_game() {
  // Initialize the map
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      map[i][j] = EMPTY_CHAR;
    }
  }

  // Create the walls
  for (int i = 0; i < MAP_HEIGHT; i++) {
    map[i][0] = WALL_CHAR;
    map[i][MAP_WIDTH - 1] = WALL_CHAR;
  }
  for (int j = 0; j < MAP_WIDTH; j++) {
    map[0][j] = WALL_CHAR;
    map[MAP_HEIGHT - 1][j] = WALL_CHAR;
  }

  // Create the player
  player_x = 1;
  player_y = 1;
  map[player_y][player_x] = PLAYER_CHAR;

  // Create the goal
  goal_x = MAP_WIDTH - 2;
  goal_y = MAP_HEIGHT - 2;
  map[goal_y][goal_x] = GOAL_CHAR;
}

// Draw the game
void draw_game() {
  // Clear the screen
  printf("\033[2J");

  // Draw the map
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }
}

// Get the player's input
int get_input() {
  int c;

  // Get the character from the user
  c = getchar();

  // Return the character
  return c;
}

// Move the player
void move_player(int dx, int dy) {
  // Check if the player can move in the given direction
  if (map[player_y + dy][player_x + dx] != WALL_CHAR) {
    // Move the player
    map[player_y][player_x] = EMPTY_CHAR;
    player_x += dx;
    player_y += dy;
    map[player_y][player_x] = PLAYER_CHAR;
  }
}

// Check if the player has won
int check_win() {
  // Check if the player is on the goal
  if (player_x == goal_x && player_y == goal_y) {
    return 1;
  } else {
    return 0;
  }
}

// Main game loop
int main() {
  // Initialize the game
  init_game();

  // Draw the game
  draw_game();

  // Main game loop
  while (1) {
    // Get the player's input
    int c = get_input();

    // Move the player
    switch (c) {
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
      case 'q':
        return 0;
    }

    // Draw the game
    draw_game();

    // Check if the player has won
    if (check_win()) {
      printf("You win!\n");
      return 0;
    }
  }

  return 0;
}