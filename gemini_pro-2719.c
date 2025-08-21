//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the map size
#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Define the player's position
int player_x = 10;
int player_y = 10;

// Define the map
char map[MAP_WIDTH][MAP_HEIGHT];

// Initialize the map
void init_map() {
  for (int x = 0; x < MAP_WIDTH; x++) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
      map[x][y] = '.';
    }
  }
}

// Generate a random map
void generate_map() {
  for (int x = 0; x < MAP_WIDTH; x++) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
      if (rand() % 100 < 20) {
        map[x][y] = '#';
      }
    }
  }
}

// Print the map
void print_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      printf("%c", map[x][y]);
    }
    printf("\n");
  }
}

// Move the player
void move_player(int dx, int dy) {
  if (map[player_x + dx][player_y + dy] == '.') {
    map[player_x][player_y] = '.';
    player_x += dx;
    player_y += dy;
    map[player_x][player_y] = '@';
  }
}

// Main game loop
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the map
  init_map();

  // Generate a random map
  generate_map();

  // Print the map
  print_map();

  // Main game loop
  while (1) {
    // Get the player's input
    char input = getchar();

    // Move the player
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

    // Print the map
    print_map();
  }

  return 0;
}