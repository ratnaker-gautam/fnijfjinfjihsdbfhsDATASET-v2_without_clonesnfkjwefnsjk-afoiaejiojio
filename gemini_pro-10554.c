//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define WIDTH 80
#define HEIGHT 24
#define NUM_BLOCKS 10
#define BLOCK_SIZE 4

// Types
typedef struct {
  int x, y;
} Point;

typedef struct {
  Point pos;
  int dir;
} Block;

// Function prototypes
void init_game(Block *blocks, int num_blocks);
void draw_game(Block *blocks, int num_blocks);
void update_game(Block *blocks, int num_blocks);
void handle_input(Block *blocks, int num_blocks);

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the blocks
  Block blocks[NUM_BLOCKS];
  init_game(blocks, NUM_BLOCKS);

  // Game loop
  while (1) {
    // Draw the game
    draw_game(blocks, NUM_BLOCKS);

    // Update the game
    update_game(blocks, NUM_BLOCKS);

    // Handle input
    handle_input(blocks, NUM_BLOCKS);
  }

  return 0;
}

// Initialize the game
void init_game(Block *blocks, int num_blocks) {
  for (int i = 0; i < num_blocks; i++) {
    blocks[i].pos.x = rand() % WIDTH;
    blocks[i].pos.y = rand() % HEIGHT;
    blocks[i].dir = rand() % 4;
  }
}

// Draw the game
void draw_game(Block *blocks, int num_blocks) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int found = 0;
      for (int i = 0; i < num_blocks; i++) {
        if (blocks[i].pos.x == x && blocks[i].pos.y == y) {
          printf("[]");
          found = 1;
          break;
        }
      }
      if (!found) {
        printf("  ");
      }
    }
    printf("\n");
  }
}

// Update the game
void update_game(Block *blocks, int num_blocks) {
  for (int i = 0; i < num_blocks; i++) {
    // Update the block's position
    switch (blocks[i].dir) {
      case 0:  // Up
        blocks[i].pos.y--;
        if (blocks[i].pos.y < 0) {
          blocks[i].pos.y = HEIGHT - 1;
        }
        break;
      case 1:  // Right
        blocks[i].pos.x++;
        if (blocks[i].pos.x >= WIDTH) {
          blocks[i].pos.x = 0;
        }
        break;
      case 2:  // Down
        blocks[i].pos.y++;
        if (blocks[i].pos.y >= HEIGHT) {
          blocks[i].pos.y = 0;
        }
        break;
      case 3:  // Left
        blocks[i].pos.x--;
        if (blocks[i].pos.x < 0) {
          blocks[i].pos.x = WIDTH - 1;
        }
        break;
    }

    // Check for collisions
    for (int j = 0; j < num_blocks; j++) {
      if (i == j) {
        continue;
      }
      if (blocks[i].pos.x == blocks[j].pos.x && blocks[i].pos.y == blocks[j].pos.y) {
        // Collision detected!
        blocks[i].dir = rand() % 4;
        blocks[j].dir = rand() % 4;
      }
    }
  }
}

// Handle input
void handle_input(Block *blocks, int num_blocks) {
  char c = getchar();
  switch (c) {
    case 'w':
      for (int i = 0; i < num_blocks; i++) {
        blocks[i].dir = 0;
      }
      break;
    case 'd':
      for (int i = 0; i < num_blocks; i++) {
        blocks[i].dir = 1;
      }
      break;
    case 's':
      for (int i = 0; i < num_blocks; i++) {
        blocks[i].dir = 2;
      }
      break;
    case 'a':
      for (int i = 0; i < num_blocks; i++) {
        blocks[i].dir = 3;
      }
      break;
    case 'q':
      exit(0);
      break;
  }
}