//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the map size
#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Define the player's position
int player_x = MAP_WIDTH / 2;
int player_y = MAP_HEIGHT / 2;

// Define the map
char map[MAP_HEIGHT][MAP_WIDTH];

// Function to generate the map
void generate_map() {
  // Seed the random number generator
  srand(time(NULL));

  // Fill the map with '.' characters
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      map[i][j] = '.';
    }
  }

  // Generate walls
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      if (rand() % 100 < 20) {
        map[i][j] = '#';
      }
    }
  }

  // Generate player
  map[player_y][player_x] = '@';
}

// Function to print the map
void print_map() {
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }
}

// Function to move the player
void move_player(int dx, int dy) {
  // Check if the player can move in the given direction
  if (map[player_y + dy][player_x + dx] != '#') {
    // Move the player
    map[player_y][player_x] = '.';
    player_x += dx;
    player_y += dy;
    map[player_y][player_x] = '@';
  }
}

// Main game loop
int main() {
  // Generate the map
  generate_map();

  // Print the map
  print_map();

  // Get player input
  char input;
  while ((input = getchar()) != 'q') {
    // Move the player based on input
    switch (input) {
      case 'w':
        move_player(0, -1);
        break;
      case 's':
        move_player(0, 1);
        break;
      case 'a':
        move_player(-1, 0);
        break;
      case 'd':
        move_player(1, 0);
        break;
    }

    // Print the map
    print_map();
  }

  return 0;
}