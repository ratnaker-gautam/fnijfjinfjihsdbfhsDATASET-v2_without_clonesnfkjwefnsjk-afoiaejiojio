//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the table size
#define TABLE_SIZE 5

// Define the number of players
#define NUM_PLAYERS 4

// Define the maximum number of rolls per player
#define MAX_ROLLS 3

// Define the minimum and maximum values for the dice
#define MIN_DIE_VALUE 1
#define MAX_DIE_VALUE 6

// Define the game states
#define GAME_STATE_PLAYING 0
#define GAME_STATE_OVER 1

// Define the player states
#define PLAYER_STATE_PLAYING 0
#define PLAYER_STATE_FINISHED 1

// Define the table
int table[TABLE_SIZE][TABLE_SIZE];

// Define the players
struct player {
  int score;
  int state;
  int rolls_left;
};

struct player players[NUM_PLAYERS];

// Initialize the game
void init_game() {
  // Initialize the table
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      table[i][j] = 0;
    }
  }

  // Initialize the players
  for (int i = 0; i < NUM_PLAYERS; i++) {
    players[i].score = 0;
    players[i].state = PLAYER_STATE_PLAYING;
    players[i].rolls_left = MAX_ROLLS;
  }
}

// Roll the dice
int roll_dice() {
  return (rand() % (MAX_DIE_VALUE - MIN_DIE_VALUE + 1)) + MIN_DIE_VALUE;
}

// Move the player
void move_player(struct player *player, int roll) {
  // Get the current position of the player
  int row = player->score / TABLE_SIZE;
  int col = player->score % TABLE_SIZE;

  // Move the player forward by the roll amount
  row += roll;
  col += roll;

  // Wrap the player around the table if necessary
  if (row >= TABLE_SIZE) {
    row -= TABLE_SIZE;
  }
  if (col >= TABLE_SIZE) {
    col -= TABLE_SIZE;
  }

  // Update the player's position
  player->score = row * TABLE_SIZE + col;
}

// Check if the player has won
int check_win(struct player *player) {
  return player->score == TABLE_SIZE * TABLE_SIZE - 1;
}

// Play the game
void play_game() {
  // Initialize the game
  init_game();

  // Game loop
  while (1) {
    // Get the current player
    struct player *player = &players[0];

    // Check if the player has finished their turn
    if (player->state == PLAYER_STATE_FINISHED) {
      // Get the next player
      player++;

      // If all players have finished their turn, end the game
      if (player == &players[NUM_PLAYERS]) {
        break;
      }
    }

    // Roll the dice
    int roll = roll_dice();

    // Move the player
    move_player(player, roll);

    // Check if the player has won
    if (check_win(player)) {
      // The player has won!
      printf("Player %d wins!\n", player - players + 1);

      // End the game
      break;
    }

    // Decrement the player's rolls left
    player->rolls_left--;

    // Check if the player has run out of rolls
    if (player->rolls_left == 0) {
      // The player has run out of rolls!
      player->state = PLAYER_STATE_FINISHED;
    }
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}