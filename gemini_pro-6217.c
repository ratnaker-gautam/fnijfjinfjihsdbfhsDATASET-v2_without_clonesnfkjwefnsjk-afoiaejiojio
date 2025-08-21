//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The map is represented as a 2D array of characters.
char map[WIDTH][HEIGHT];

// The player's position is stored in a structure.
struct player {
  int x;
  int y;
};

// The player's structure is initialized to the center of the map.
struct player player = {WIDTH / 2, HEIGHT / 2};

// The function generates a new map.
void generate_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      // Generate a random character for each tile.
      map[x][y] = rand() % 255;
    }
  }
}

// The function draws the map to the console.
void draw_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      // Print the character for the tile.
      printf("%c", map[x][y]);
    }

    // Print a newline character at the end of each line.
    printf("\n");
  }
}

// The function moves the player in the specified direction.
void move_player(int dx, int dy) {
  // Check if the player is trying to move off the map.
  if (player.x + dx < 0 || player.x + dx >= WIDTH || player.y + dy < 0 || player.y + dy >= HEIGHT) {
    return;
  }

  // Move the player.
  player.x += dx;
  player.y += dy;
}

// The main game loop.
int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Generate a new map.
  generate_map();

  // Draw the map to the console.
  draw_map();

  // Start the game loop.
  while (1) {
    // Get the player's input.
    char input = getchar();

    // Move the player based on the input.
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
      case 'q':
        return 0;
    }

    // Redraw the map.
    draw_map();
  }

  return 0;
}