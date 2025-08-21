//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of players and the size of the grid
#define NUM_PLAYERS 4
#define GRID_SIZE 10

// Define the possible directions
typedef enum {
  UP,
  DOWN,
  LEFT,
  RIGHT
} direction_t;

// Define the player struct
typedef struct {
  int x;
  int y;
  direction_t direction;
} player_t;

// Define the grid struct
typedef struct {
  int cells[GRID_SIZE][GRID_SIZE];
} grid_t;

// Initialize the grid
void init_grid(grid_t *grid) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid->cells[i][j] = 0;
    }
  }
}

// Print the grid
void print_grid(grid_t *grid) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid->cells[i][j]);
    }
    printf("\n");
  }
}

// Move a player in a given direction
void move_player(player_t *player, direction_t direction) {
  switch (direction) {
    case UP:
      player->y--;
      break;
    case DOWN:
      player->y++;
      break;
    case LEFT:
      player->x--;
      break;
    case RIGHT:
      player->x++;
      break;
  }

  // Wrap around the edges of the grid
  if (player->x < 0) {
    player->x = GRID_SIZE - 1;
  } else if (player->x >= GRID_SIZE) {
    player->x = 0;
  }
  if (player->y < 0) {
    player->y = GRID_SIZE - 1;
  } else if (player->y >= GRID_SIZE) {
    player->y = 0;
  }
}

// Check if a player has won
int check_win(player_t *player) {
  return (player->x == 0 && player->y == 0);
}

// Main game loop
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  grid_t grid;
  init_grid(&grid);

  // Initialize the players
  player_t players[NUM_PLAYERS];
  for (int i = 0; i < NUM_PLAYERS; i++) {
    players[i].x = rand() % GRID_SIZE;
    players[i].y = rand() % GRID_SIZE;
    players[i].direction = rand() % 4;
  }

  // Game loop
  while (1) {
    // Print the grid
    print_grid(&grid);

    // Get input from the players
    for (int i = 0; i < NUM_PLAYERS; i++) {
      char input;
      printf("Player %d, enter a direction (u/d/l/r): ", i + 1);
      scanf(" %c", &input);

      switch (input) {
        case 'u':
          players[i].direction = UP;
          break;
        case 'd':
          players[i].direction = DOWN;
          break;
        case 'l':
          players[i].direction = LEFT;
          break;
        case 'r':
          players[i].direction = RIGHT;
          break;
      }
    }

    // Move the players
    for (int i = 0; i < NUM_PLAYERS; i++) {
      move_player(&players[i], players[i].direction);
    }

    // Check if any players have won
    for (int i = 0; i < NUM_PLAYERS; i++) {
      if (check_win(&players[i])) {
        printf("Player %d wins!\n", i + 1);
        return 0;
      }
    }
  }

  return 0;
}