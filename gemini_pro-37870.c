//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define WIDTH 80
#define HEIGHT 25
#define NUM_INVADERS 20
#define BULLET_COUNT 10

// Types
typedef struct {
  int x, y;
  int dx, dy;
  int alive;
} Invader;

typedef struct {
  int x, y;
  int dx, dy;
  int alive;
} Bullet;

typedef struct {
  Invader invaders[NUM_INVADERS];
  Bullet bullets[BULLET_COUNT];
  int score;
} GameState;

// Prototypes
void init_game(GameState *state);
void update_game(GameState *state);
void draw_game(GameState *state);
void check_collisions(GameState *state);

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the game state
  GameState state;
  init_game(&state);

  // Game loop
  while (1) {
    // Update the game state
    update_game(&state);

    // Draw the game state
    draw_game(&state);

    // Check for collisions
    check_collisions(&state);
  }

  return 0;
}

// Initialize the game state
void init_game(GameState *state) {
  // Initialize the invaders
  for (int i = 0; i < NUM_INVADERS; i++) {
    state->invaders[i].x = rand() % WIDTH;
    state->invaders[i].y = rand() % 10 + 5;
    state->invaders[i].dx = 1;
    state->invaders[i].dy = 1;
    state->invaders[i].alive = 1;
  }

  // Initialize the bullets
  for (int i = 0; i < BULLET_COUNT; i++) {
    state->bullets[i].x = -1;
    state->bullets[i].y = -1;
    state->bullets[i].dx = 0;
    state->bullets[i].dy = 0;
    state->bullets[i].alive = 0;
  }

  // Initialize the score
  state->score = 0;
}

// Update the game state
void update_game(GameState *state) {
  // Update the invaders
  for (int i = 0; i < NUM_INVADERS; i++) {
    // Move the invader
    state->invaders[i].x += state->invaders[i].dx;
    state->invaders[i].y += state->invaders[i].dy;

    // Check if the invader has reached the edge of the screen
    if (state->invaders[i].x < 0 || state->invaders[i].x > WIDTH - 1) {
      state->invaders[i].dx = -state->invaders[i].dx;
    }
    if (state->invaders[i].y < 0 || state->invaders[i].y > HEIGHT - 1) {
      state->invaders[i].dy = -state->invaders[i].dy;
    }
  }

  // Update the bullets
  for (int i = 0; i < BULLET_COUNT; i++) {
    // Move the bullet
    state->bullets[i].x += state->bullets[i].dx;
    state->bullets[i].y += state->bullets[i].dy;

    // Check if the bullet has reached the edge of the screen
    if (state->bullets[i].x < 0 || state->bullets[i].x > WIDTH - 1 || state->bullets[i].y < 0 || state->bullets[i].y > HEIGHT - 1) {
      state->bullets[i].alive = 0;
    }
  }
}

// Draw the game state
void draw_game(GameState *state) {
  // Clear the screen
  printf("\033[2J");

  // Draw the invaders
  for (int i = 0; i < NUM_INVADERS; i++) {
    if (state->invaders[i].alive) {
      printf("\033[%d;%dH@", state->invaders[i].y, state->invaders[i].x);
    }
  }

  // Draw the bullets
  for (int i = 0; i < BULLET_COUNT; i++) {
    if (state->bullets[i].alive) {
      printf("\033[%d;%dH*", state->bullets[i].y, state->bullets[i].x);
    }
  }

  // Draw the score
  printf("\033[%d;%dHScore: %d", HEIGHT, 0, state->score);
}

// Check for collisions
void check_collisions(GameState *state) {
  // Check for collisions between the bullets and the invaders
  for (int i = 0; i < BULLET_COUNT; i++) {
    for (int j = 0; j < NUM_INVADERS; j++) {
      if (state->bullets[i].alive && state->invaders[j].alive && state->bullets[i].x == state->invaders[j].x && state->bullets[i].y == state->invaders[j].y) {
        state->bullets[i].alive = 0;
        state->invaders[j].alive = 0;
        state->score += 10;
      }
    }
  }

  // Check for collisions between the invaders and the player
  for (int i = 0; i < NUM_INVADERS; i++) {
    if (state->invaders[i].alive && state->invaders[i].y == HEIGHT - 1) {
      printf("Game over!\n");
      exit(0);
    }
  }
}