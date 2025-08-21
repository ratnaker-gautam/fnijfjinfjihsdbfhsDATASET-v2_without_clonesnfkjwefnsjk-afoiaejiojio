//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Map size
#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Player position
int player_x, player_y;

// Map
char map[MAP_HEIGHT][MAP_WIDTH];

// Function to generate a random map
void generate_map() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the map
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      // Generate a random character
      char c = rand() % 26 + 'a';

      // Place the character in the map
      map[y][x] = c;
    }
  }

  // Place the player in the map
  player_x = rand() % MAP_WIDTH;
  player_y = rand() % MAP_HEIGHT;
}

// Function to print the map
void print_map() {
  // Print the map
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      printf("%c", map[y][x]);
    }
    printf("\n");
  }
}

// Function to move the player
void move_player(int dx, int dy) {
  // Check if the player is moving out of bounds
  if (player_x + dx < 0 || player_x + dx >= MAP_WIDTH ||
      player_y + dy < 0 || player_y + dy >= MAP_HEIGHT) {
    return;
  }

  // Move the player
  player_x += dx;
  player_y += dy;
}

// Main function
int main() {
  // Generate the map
  generate_map();

  // Print the map
  print_map();

  // Get the player's input
  while (1) {
    char c = getchar();

    // Move the player based on the input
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

    // Print the map
    print_map();
  }

  return 0;
}