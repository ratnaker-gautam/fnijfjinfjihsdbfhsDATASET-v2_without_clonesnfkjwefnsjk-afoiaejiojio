//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

// Global variables
int invader_x = 0;
int invader_y = 0;
int invader_speed = 1;
int direction = 1;
int game_over = 0;

void draw_invaders() {
  for (int y = invader_y; y < MAX_HEIGHT; y++) {
    for (int x = invader_x; x < MAX_WIDTH; x++) {
      if (x == invader_x && y == invader_y) {
        printf("O ");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void move_invaders() {
  switch (direction) {
    case 1:
      invader_x++;
      break;
    case 2:
      invader_x--;
      break;
  }

  if (invader_x >= MAX_WIDTH - 1) {
    direction = 2;
  } else if (invader_x <= 0) {
    direction = 1;
  }

  invader_y++;
}

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Game loop
  while (!game_over) {
    draw_invaders();
    move_invaders();

    // Check if the invader has reached the bottom of the screen
    if (invader_y >= MAX_HEIGHT - 1) {
      game_over = 1;
    }

    // Pause the game
    sleep(0.1);
  }

  // Game over message
  printf("Game over!");

  return 0;
}