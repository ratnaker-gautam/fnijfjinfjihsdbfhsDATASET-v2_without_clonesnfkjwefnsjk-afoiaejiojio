//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Star map dimensions
#define WIDTH 80
#define HEIGHT 25

// Player ship position
int player_x, player_y;

// Star map
char star_map[WIDTH][HEIGHT];

// Initialize star map
void init_star_map() {
  // Seed random number generator
  srand(time(NULL));

  // Generate stars
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (rand() % 100 < 50) {
        star_map[i][j] = '*';
      } else {
        star_map[i][j] = ' ';
      }
    }
  }

  // Place player ship
  player_x = WIDTH / 2;
  player_y = HEIGHT / 2;
}

// Draw star map
void draw_star_map() {
  // Clear screen
  printf("\033[2J");

  // Draw stars
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%c", star_map[i][j]);
    }
    printf("\n");
  }

  // Draw player ship
  printf("\033[%d;%dH", player_y + 1, player_x + 1);
  printf("^");
}

// Move player ship
void move_player_ship(char input) {
  switch (input) {
    case 'w':
      player_y--;
      break;
    case 'a':
      player_x--;
      break;
    case 's':
      player_y++;
      break;
    case 'd':
      player_x++;
      break;
  }

  // Keep player ship within bounds
  if (player_x < 0) player_x = 0;
  if (player_x >= WIDTH) player_x = WIDTH - 1;
  if (player_y < 0) player_y = 0;
  if (player_y >= HEIGHT) player_y = HEIGHT - 1;
}

// Main game loop
int main() {
  // Initialize star map
  init_star_map();

  // Main game loop
  while (1) {
    // Draw star map
    draw_star_map();

    // Get input
    char input = getchar();

    // Move player ship
    move_player_ship(input);
  }

  return 0;
}