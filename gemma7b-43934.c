//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of invaders
#define NUM_INVADERS 10

// Define the invader's movement direction
#define MOVE_RIGHT 1
#define MOVE_LEFT -1

// Define the invader's shooting direction
#define SHOOT_UP -1
#define SHOOT_DOWN 1

// Define the invader's health
#define INVADER_HEALTH 3

// Define the player's health
#define PLAYER_HEALTH 5

// Define the game over message
#define GAME_OVER "Game Over!"

// Global variables
int invaders_x[NUM_INVADERS];
int invaders_y[NUM_INVADERS];
int invader_direction = MOVE_RIGHT;
int invader_shoot_direction = SHOOT_UP;
int player_health = PLAYER_HEALTH;
int game_over = 0;

void initialize_invaders() {
  for (int i = 0; i < NUM_INVADERS; i++) {
    invaders_x[i] = i * 20;
    invaders_y[i] = 0;
  }
}

void move_invaders() {
  switch (invader_direction) {
    case MOVE_RIGHT:
      for (int i = 0; i < NUM_INVADERS; i++) {
        invaders_x[i]++;
      }
      break;
    case MOVE_LEFT:
      for (int i = 0; i < NUM_INVADERS; i++) {
        invaders_x[i]--;
      }
      break;
  }
}

void shoot_invaders() {
  switch (invader_shoot_direction) {
    case SHOOT_UP:
      for (int i = 0; i < NUM_INVADERS; i++) {
        invaders_y[i]--;
      }
      break;
    case SHOOT_DOWN:
      for (int i = 0; i < NUM_INVADERS; i++) {
        invaders_y[i]++;
      }
      break;
  }
}

void check_game_over() {
  if (invaders_y[0] >= 20) {
    game_over = 1;
  } else if (player_health == 0) {
    game_over = 1;
  }
}

int main() {
  initialize_invaders();

  // Game loop
  while (!game_over) {
    move_invaders();
    shoot_invaders();
    check_game_over();
  }

  // Game over message
  printf("%s\n", GAME_OVER);

  return 0;
}