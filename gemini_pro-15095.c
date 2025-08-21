//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the map size
#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Define the player's position
int player_x = 0;
int player_y = 0;

// Define the map
char map[MAP_HEIGHT][MAP_WIDTH];

// Function to generate the map
void generate_map() {
  // Initialize the map with walls
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      map[y][x] = '#';
    }
  }

  // Create a random number generator
  srand(time(NULL));

  // Generate rooms
  for (int i = 0; i < 10; i++) {
    // Generate a random room size
    int room_width = rand() % 10 + 5;
    int room_height = rand() % 10 + 5;

    // Generate a random room position
    int room_x = rand() % (MAP_WIDTH - room_width);
    int room_y = rand() % (MAP_HEIGHT - room_height);

    // Create the room
    for (int y = room_y; y < room_y + room_height; y++) {
      for (int x = room_x; x < room_x + room_width; x++) {
        map[y][x] = '.';
      }
    }
  }

  // Generate corridors
  for (int i = 0; i < 10; i++) {
    // Generate a random corridor length
    int corridor_length = rand() % 10 + 5;

    // Generate a random corridor direction
    int corridor_direction = rand() % 2;

    // Generate a random corridor position
    int corridor_x = rand() % (MAP_WIDTH - corridor_length);
    int corridor_y = rand() % (MAP_HEIGHT - corridor_length);

    // Create the corridor
    if (corridor_direction == 0) {
      for (int x = corridor_x; x < corridor_x + corridor_length; x++) {
        map[corridor_y][x] = '.';
      }
    } else {
      for (int y = corridor_y; y < corridor_y + corridor_length; y++) {
        map[y][corridor_x] = '.';
      }
    }
  }

  // Place the player
  player_x = rand() % MAP_WIDTH;
  player_y = rand() % MAP_HEIGHT;
}

// Function to print the map
void print_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      printf("%c", map[y][x]);
    }
    printf("\n");
  }
}

// Function to handle player input
void handle_input() {
  char input = getchar();

  switch (input) {
    case 'w':
      player_y--;
      break;
    case 's':
      player_y++;
      break;
    case 'a':
      player_x--;
      break;
    case 'd':
      player_x++;
      break;
  }
}

// Function to update the game state
void update_game() {
  // Check if the player has hit a wall
  if (map[player_y][player_x] == '#') {
    // Move the player back to the previous position
    player_x = player_x - 1;
    player_y = player_y - 1;
  }
}

// Main game loop
int main() {
  // Generate the map
  generate_map();

  // Print the map
  print_map();

  // Handle player input
  while (1) {
    handle_input();

    // Update the game state
    update_game();

    // Print the map
    print_map();
  }

  return 0;
}