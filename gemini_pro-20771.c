//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Size of the game board
#define BOARD_WIDTH 4
#define BOARD_HEIGHT 4

// Number of pairs to find
#define NUM_PAIRS 8

// Tile states
#define TILE_CLOSED 0
#define TILE_OPENED 1
#define TILE_MATCHED 2

// Game board
int board[BOARD_WIDTH][BOARD_HEIGHT];

// Tile positions
int tile_positions[NUM_PAIRS * 2][2];

// Player's guesses
int guesses[2][2];

// Game state
int game_state = 0; // 0 = playing, 1 = won, -1 = lost

void initialize_game() {
  // Initialize the game board
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      board[i][j] = TILE_CLOSED;
    }
  }

  // Generate the tile positions
  for (int i = 0; i < NUM_PAIRS; i++) {
    int x1, y1, x2, y2;
    do {
      x1 = rand() % BOARD_WIDTH;
      y1 = rand() % BOARD_HEIGHT;
      x2 = rand() % BOARD_WIDTH;
      y2 = rand() % BOARD_HEIGHT;
    } while (board[x1][y1] != TILE_CLOSED || board[x2][y2] != TILE_CLOSED || x1 == x2 && y1 == y2);
    tile_positions[i * 2][0] = x1;
    tile_positions[i * 2][1] = y1;
    tile_positions[i * 2 + 1][0] = x2;
    tile_positions[i * 2 + 1][1] = y2;
  }
}

void print_board() {
  printf("  ");
  for (int i = 0; i < BOARD_WIDTH; i++) {
    printf("%d ", i);
  }
  printf("\n");
  for (int i = 0; i < BOARD_WIDTH; i++) {
    printf("%d ", i);
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      switch (board[i][j]) {
      case TILE_CLOSED:
        printf("[] ");
        break;
      case TILE_OPENED:
        printf("%d ", tile_positions[i * BOARD_WIDTH + j][0]);
        break;
      case TILE_MATCHED:
        printf("  ");
        break;
      }
    }
    printf("\n");
  }
}

int get_tile_value(int x, int y) {
  return tile_positions[y * BOARD_WIDTH + x][0];
}

int is_tile_matched(int x1, int y1, int x2, int y2) {
  return tile_positions[y1 * BOARD_WIDTH + x1][0] == tile_positions[y2 * BOARD_WIDTH + x2][0];
}

void open_tile(int x, int y) {
  board[x][y] = TILE_OPENED;
}

void close_tile(int x, int y) {
  board[x][y] = TILE_CLOSED;
}

void match_tile(int x1, int y1, int x2, int y2) {
  board[x1][y1] = TILE_MATCHED;
  board[x2][y2] = TILE_MATCHED;
}

int check_for_win() {
  for (int i = 0; i < BOARD_WIDTH; i++) {
    for (int j = 0; j < BOARD_HEIGHT; j++) {
      if (board[i][j] != TILE_MATCHED) {
        return 0;
      }
    }
  }
  return 1;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the game
  initialize_game();

  // Main game loop
  while (game_state == 0) {
    // Print the game board
    print_board();

    // Get the player's first guess
    printf("Enter the coordinates of the first tile to open (x, y): ");
    scanf("%d %d", &guesses[0][0], &guesses[0][1]);

    // Open the first tile
    open_tile(guesses[0][0], guesses[0][1]);

    // Get the player's second guess
    printf("Enter the coordinates of the second tile to open (x, y): ");
    scanf("%d %d", &guesses[1][0], &guesses[1][1]);

    // Open the second tile
    open_tile(guesses[1][0], guesses[1][1]);

    // Check if the tiles match
    if (is_tile_matched(guesses[0][0], guesses[0][1], guesses[1][0], guesses[1][1])) {
      // The tiles match, so mark them as matched
      match_tile(guesses[0][0], guesses[0][1], guesses[1][0], guesses[1][1]);
    } else {
      // The tiles don't match, so close them
      close_tile(guesses[0][0], guesses[0][1]);
      close_tile(guesses[1][0], guesses[1][1]);
    }

    // Check if the player has won
    if (check_for_win()) {
      game_state = 1;
    }
  }

  // Print the game board
  print_board();

  // Print the game result
  if (game_state == 1) {
    printf("Congratulations! You won!\n");
  } else {
    printf("Game over! You lost.\n");
  }

  return 0;
}