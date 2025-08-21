//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 25

// Define the grid
int grid[MAX_WIDTH][MAX_HEIGHT];

// Define Pac-Man's position
int pac_man_x = 0;
int pac_man_y = 0;

// Define the direction of Pac-Man
int pac_man_dir = 0;

// Define the food's position
int food_x = MAX_WIDTH / 2;
int food_y = MAX_HEIGHT / 2;

// Define the game loop flag
int game_loop = 1;

// Initialize the grid
void initialize_grid() {
  for (int x = 0; x < MAX_WIDTH; x++) {
    for (int y = 0; y < MAX_HEIGHT; y++) {
      grid[x][y] = 0;
    }
  }
}

// Place the food
void place_food() {
  food_x = rand() % MAX_WIDTH;
  food_y = rand() % MAX_HEIGHT;
  grid[food_x][food_y] = 1;
}

// Move Pac-Man
void move_pac_man() {
  switch (pac_man_dir) {
    case 0:
      pac_man_x--;
      break;
    case 1:
      pac_man_x++;
      break;
    case 2:
      pac_man_y--;
      break;
    case 3:
      pac_man_y++;
      break;
  }

  // If Pac-Man reaches the food, eat it
  if (grid[pac_man_x][pac_man_y] == 1) {
    place_food();
  }

  // If Pac-Man reaches the border, game over
  if (pac_man_x < 0 || pac_man_x >= MAX_WIDTH || pac_man_y < 0 || pac_man_y >= MAX_HEIGHT) {
    game_loop = 0;
  }
}

// Draw the grid
void draw_grid() {
  for (int x = 0; x < MAX_WIDTH; x++) {
    for (int y = 0; y < MAX_HEIGHT; y++) {
      printf("%c ", grid[x][y] ? '#' : '.');
    }
    printf("\n");
  }
}

// Main game loop
int main() {
  initialize_grid();
  place_food();

  // Seed the random number generator
  srand(time(NULL));

  // Game loop
  while (game_loop) {
    draw_grid();
    move_pac_man();
  }

  // Game over message
  printf("Game over!");

  return 0;
}