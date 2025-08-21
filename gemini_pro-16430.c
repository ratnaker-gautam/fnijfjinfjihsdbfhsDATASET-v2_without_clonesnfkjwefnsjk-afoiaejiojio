//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 4

// Define the possible game states
#define GAME_STATE_PLAYING 0
#define GAME_STATE_WON 1
#define GAME_STATE_LOST 2

// Define the possible player moves
#define MOVE_UP 0
#define MOVE_DOWN 1
#define MOVE_LEFT 2
#define MOVE_RIGHT 3

// Define the possible tile values
#define TILE_EMPTY 0
#define TILE_2 2
#define TILE_4 4
#define TILE_8 8
#define TILE_16 16
#define TILE_32 32
#define TILE_64 64
#define TILE_128 128
#define TILE_256 256
#define TILE_512 512
#define TILE_1024 1024
#define TILE_2048 2048

// Define the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Define the player's score
int score;

// Define the game state
int game_state;

// Initialize the game board
void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = TILE_EMPTY;
    }
  }

  // Add two random tiles to the board
  add_random_tile();
  add_random_tile();
}

// Add a random tile to the board
void add_random_tile() {
  // Get a list of all the empty tiles on the board
  int empty_tiles[BOARD_SIZE * BOARD_SIZE];
  int num_empty_tiles = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == TILE_EMPTY) {
        empty_tiles[num_empty_tiles] = i * BOARD_SIZE + j;
        num_empty_tiles++;
      }
    }
  }

  // If there are no empty tiles, the game is over
  if (num_empty_tiles == 0) {
    game_state = GAME_STATE_LOST;
    return;
  }

  // Choose a random empty tile
  int random_tile = empty_tiles[rand() % num_empty_tiles];

  // Set the random tile to a value of 2 or 4
  board[random_tile / BOARD_SIZE][random_tile % BOARD_SIZE] = (rand() % 2) ? TILE_2 : TILE_4;
}

// Move the tiles in the given direction
void move_tiles(int direction) {
  // Shift the tiles in the given direction
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] != TILE_EMPTY) {
        int next_i = i;
        int next_j = j;
        while (next_i >= 0 && next_i < BOARD_SIZE && next_j >= 0 && next_j < BOARD_SIZE && board[next_i][next_j] == TILE_EMPTY) {
          next_i += (direction == MOVE_UP) ? -1 : (direction == MOVE_DOWN) ? 1 : 0;
          next_j += (direction == MOVE_LEFT) ? -1 : (direction == MOVE_RIGHT) ? 1 : 0;
        }

        if (next_i >= 0 && next_i < BOARD_SIZE && next_j >= 0 && next_j < BOARD_SIZE && board[next_i][next_j] == board[i][j]) {
          board[next_i][next_j] *= 2;
          board[i][j] = TILE_EMPTY;
          score += board[next_i][next_j];
        } else {
          board[next_i][next_j] = board[i][j];
          board[i][j] = TILE_EMPTY;
        }
      }
    }
  }
}

// Check if the game is won
int check_if_won() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == TILE_2048) {
        return 1;
      }
    }
  }

  return 0;
}

// Check if the game is lost
int check_if_lost() {
  // Check if there are any empty tiles
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == TILE_EMPTY) {
        return 0;
      }
    }
  }

  // Check if there are any moves that can be made
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (i > 0 && board[i][j] == board[i - 1][j]) {
        return 0;
      }
      if (i < BOARD_SIZE - 1 && board[i][j] == board[i + 1][j]) {
        return 0;
      }
      if (j > 0 && board[i][j] == board[i][j - 1]) {
        return 0;
      }
      if (j < BOARD_SIZE - 1 && board[i][j] == board[i][j + 1]) {
        return 0;
      }
    }
  }

  return 1;
}

// Print the game board
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%d ", board[i][j]);
    }
    printf("\n");
  }
}

// Get the player's move
int get_player_move() {
  char move;
  printf("Enter your move (w, a, s, d): ");
  scanf(" %c", &move);

  switch (move) {
    case 'w':
      return MOVE_UP;
    case 'a':
      return MOVE_LEFT;
    case 's':
      return MOVE_DOWN;
    case 'd':
      return MOVE_RIGHT;
    default:
      return -1;
  }
}

// Play the game
void play_game() {
  // Initialize the game
  init_board();

  // While the game is not over
  while (game_state == GAME_STATE_PLAYING) {
    // Print the game board
    print_board();

    // Get the player's move
    int move = get_player_move();

    // Move the tiles in the given direction
    move_tiles(move);

    // Add a random tile to the board
    add_random_tile();

    // Check if the game is won
    if (check_if_won()) {
      game_state = GAME_STATE_WON;
    }

    // Check if the game is lost
    if (check_if_lost()) {
      game_state = GAME_STATE_LOST;
    }
  }

  // Print the final game board
  print_board();

  // Print the game state
  if (game_state == GAME_STATE_WON) {
    printf("You win!");
  } else if (game_state == GAME_STATE_LOST) {
    printf("You lose!");
  }
}

// Main function
int main() {
  // Set the random seed
  srand(time(NULL));

  // Play the game
  play_game();

  return 0;
}