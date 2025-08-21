//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: peaceful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Initialize the game world
char world[HEIGHT][WIDTH];
int player_x, player_y;

// Initialize the player's inventory
int inventory[10];

// Initialize the game's state
int game_over = 0;

// Generate a new world
void generate_world() {
  // Set all cells to empty
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      world[y][x] = '.';
    }
  }

  // Place the player in the center of the world
  player_x = WIDTH / 2;
  player_y = HEIGHT / 2;

  // Place some trees in the world
  for (int i = 0; i < 100; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    world[y][x] = 'T';
  }

  // Place some rocks in the world
  for (int i = 0; i < 100; i++) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    world[y][x] = 'R';
  }
}

// Draw the game world
void draw_world() {
  // Clear the screen
  printf("\033[2J");

  // Print the world
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", world[y][x]);
    }
    printf("\n");
  }

  // Print the player's inventory
  printf("Inventory: ");
  for (int i = 0; i < 10; i++) {
    printf("%d ", inventory[i]);
  }
  printf("\n");
}

// Get the player's input
void get_input() {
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
    case 'q':
      game_over = 1;
      break;
  }
}

// Update the game world
void update_world() {
  // Check if the player has collided with a tree
  if (world[player_y][player_x] == 'T') {
    inventory[0]++;
    world[player_y][player_x] = '.';
  }

  // Check if the player has collided with a rock
  if (world[player_y][player_x] == 'R') {
    inventory[1]++;
    world[player_y][player_x] = '.';
  }

  // Check if the player has fallen off the edge of the world
  if (player_x < 0 || player_x >= WIDTH || player_y < 0 || player_y >= HEIGHT) {
    game_over = 1;
  }
}

// Main game loop
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a new world
  generate_world();

  // Draw the game world
  draw_world();

  // Main game loop
  while (!game_over) {
    // Get the player's input
    get_input();

    // Update the game world
    update_world();

    // Draw the game world
    draw_world();
  }

  // Game over
  printf("Game over!\n");

  return 0;
}