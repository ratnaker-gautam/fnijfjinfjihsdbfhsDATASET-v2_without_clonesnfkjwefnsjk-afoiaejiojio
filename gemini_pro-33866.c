//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the table size
#define TABLE_SIZE 5

// Define the number of players
#define NUM_PLAYERS 2

// Define the number of dice
#define NUM_DICE 2

// Define the maximum number on a die
#define MAX_DIE_VALUE 6

// Create the table
int table[TABLE_SIZE][TABLE_SIZE];

// Create the players
struct player {
  int x;
  int y;
};

struct player players[NUM_PLAYERS];

// Create the dice
int dice[NUM_DICE];

// Initialize the table
void init_table() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      table[i][j] = 0;
    }
  }
}

// Initialize the players
void init_players() {
  for (int i = 0; i < NUM_PLAYERS; i++) {
    players[i].x = 0;
    players[i].y = 0;
  }
}

// Initialize the dice
void init_dice() {
  for (int i = 0; i < NUM_DICE; i++) {
    dice[i] = 1;
  }
}

// Roll the dice
void roll_dice() {
  for (int i = 0; i < NUM_DICE; i++) {
    dice[i] = rand() % MAX_DIE_VALUE + 1;
  }
}

// Move a player
void move_player(struct player *player, int dx, int dy) {
  player->x += dx;
  player->y += dy;

  // Check if the player has reached the end of the table
  if (player->x == TABLE_SIZE || player->y == TABLE_SIZE) {
    printf("Player %d has reached the end of the table!\n", player - players);
  }
}

// Draw the table
void draw_table() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      printf("%d ", table[i][j]);
    }
    printf("\n");
  }
}

// Main game loop
void game_loop() {
  while (1) {
    // Roll the dice
    roll_dice();

    // Move the players
    for (int i = 0; i < NUM_PLAYERS; i++) {
      move_player(&players[i], dice[0], dice[1]);
    }

    // Draw the table
    draw_table();

    // Check if a player has reached the end of the table
    for (int i = 0; i < NUM_PLAYERS; i++) {
      if (players[i].x == TABLE_SIZE || players[i].y == TABLE_SIZE) {
        printf("Player %d has won!\n", i);
        return;
      }
    }
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the table
  init_table();

  // Initialize the players
  init_players();

  // Initialize the dice
  init_dice();

  // Start the game loop
  game_loop();

  return 0;
}