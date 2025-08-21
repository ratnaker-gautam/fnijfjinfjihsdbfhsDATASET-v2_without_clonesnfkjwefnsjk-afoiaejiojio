//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Generate a random integer between min and max
int random_int(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Create a new dungeon level
void generate_dungeon(int level) {
  // Set the size of the dungeon
  int width = 80;
  int height = 21;

  // Create a 2D array to represent the dungeon
  char dungeon[height][width];

  // Initialize the dungeon with empty spaces
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      dungeon[y][x] = ' ';
    }
  }

  // Generate the walls of the dungeon
  for (int y = 0; y < height; y++) {
    dungeon[y][0] = '#';
    dungeon[y][width - 1] = '#';
  }
  for (int x = 0; x < width; x++) {
    dungeon[0][x] = '#';
    dungeon[height - 1][x] = '#';
  }

  // Generate the rooms of the dungeon
  int num_rooms = random_int(5, 10);
  for (int i = 0; i < num_rooms; i++) {
    int room_width = random_int(5, 10);
    int room_height = random_int(5, 10);
    int room_x = random_int(1, width - room_width - 1);
    int room_y = random_int(1, height - room_height - 1);

    for (int y = room_y; y < room_y + room_height; y++) {
      for (int x = room_x; x < room_x + room_width; x++) {
        dungeon[y][x] = '.';
      }
    }
  }

  // Generate the player's starting position
  int player_x = random_int(1, width - 1);
  int player_y = random_int(1, height - 1);
  dungeon[player_y][player_x] = '@';

  // Generate the stairs to the next level
  int stairs_x = random_int(1, width - 1);
  int stairs_y = random_int(1, height - 1);
  dungeon[stairs_y][stairs_x] = '>';

  // Print the dungeon to the console
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      printf("%c", dungeon[y][x]);
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the first dungeon level
  generate_dungeon(1);

  return 0;
}