//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Define the map size
#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Define the player character
#define PLAYER_CHAR '@'

// Define the wall character
#define WALL_CHAR '#'

// Define the empty space character
#define EMPTY_CHAR ' '

// Define the goal character
#define GOAL_CHAR 'G'

// Create the map
char map[MAP_HEIGHT][MAP_WIDTH];

// Create the player position
int player_x = 0;
int player_y = 0;

// Create the goal position
int goal_x = 79;
int goal_y = 24;

// Create the function to print the map
void print_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      printf("%c", map[y][x]);
    }
    printf("\n");
  }
}

// Create the function to check if the player has won
int check_win() {
  return player_x == goal_x && player_y == goal_y;
}

// Create the function to move the player
void move_player(int dx, int dy) {
  // Check if the player can move in the given direction
  if (map[player_y + dy][player_x + dx] != WALL_CHAR) {
    // Move the player
    player_x += dx;
    player_y += dy;
  }
}

// Create the function to play the game
void play_game() {
  // Print the map
  print_map();

  // Check if the player has won
  if (check_win()) {
    printf("You win!\n");
    return;
  }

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
    default:
      break;
  }

  // Recursively call the play_game function
  play_game();
}

// Create the function to initialize the map
void init_map() {
  // Set all the map cells to empty
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      map[y][x] = EMPTY_CHAR;
    }
  }

  // Create the walls around the map
  for (int y = 0; y < MAP_HEIGHT; y++) {
    map[y][0] = WALL_CHAR;
    map[y][MAP_WIDTH - 1] = WALL_CHAR;
  }
  for (int x = 0; x < MAP_WIDTH; x++) {
    map[0][x] = WALL_CHAR;
    map[MAP_HEIGHT - 1][x] = WALL_CHAR;
  }

  // Place the player in the starting position
  map[player_y][player_x] = PLAYER_CHAR;

  // Place the goal in the ending position
  map[goal_y][goal_x] = GOAL_CHAR;
}

int main() {
  // Initialize the map
  init_map();

  // Play the game
  play_game();

  return 0;
}