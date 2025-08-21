//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

// Define the board size
#define BOARD_WIDTH 28
#define BOARD_HEIGHT 31

// Define the Pac-Man character
#define PACMAN_SYMBOL "^"

// Define the ghost characters
#define GHOST_SYMBOLS {">", "v", "<", "^"}

// Define the wall character
#define WALL_SYMBOL "#"

// Define the pellet character
#define PELLET_SYMBOL "."

// Define the power pellet character
#define POWER_PELLET_SYMBOL "*"

// Define the four directions
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

// Define the game states
#define GAME_RUNNING 0
#define GAME_OVER 1

// Define the game board
char board[BOARD_HEIGHT][BOARD_WIDTH];

// Define the Pac-Man position
int pacman_x;
int pacman_y;

// Define the ghost positions
int ghost_x[4];
int ghost_y[4];

// Define the direction of the ghosts
int ghost_direction[4];

// Define the game state
int game_state;

// Initialize the game
void init_game() {
  // Set the game state to running
  game_state = GAME_RUNNING;

  // Set the initial position of Pac-Man
  pacman_x = BOARD_WIDTH / 2;
  pacman_y = BOARD_HEIGHT / 2;

  // Set the initial positions of the ghosts
  ghost_x[0] = 1;
  ghost_y[0] = 1;
  ghost_direction[0] = RIGHT;
  ghost_x[1] = BOARD_WIDTH - 2;
  ghost_y[1] = 1;
  ghost_direction[1] = LEFT;
  ghost_x[2] = 1;
  ghost_y[2] = BOARD_HEIGHT - 2;
  ghost_direction[2] = RIGHT;
  ghost_x[3] = BOARD_WIDTH - 2;
  ghost_y[3] = BOARD_HEIGHT - 2;
  ghost_direction[3] = LEFT;

  // Initialize the game board
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      if (i == 0 || i == BOARD_HEIGHT - 1 || j == 0 || j == BOARD_WIDTH - 1) {
        board[i][j] = WALL_SYMBOL;
      } else {
        board[i][j] = PELLET_SYMBOL;
      }
    }
  }

  // Place the power pellets
  board[1][1] = POWER_PELLET_SYMBOL;
  board[BOARD_HEIGHT - 2][BOARD_WIDTH - 2] = POWER_PELLET_SYMBOL;
}

// Draw the game board
void draw_board() {
  for (int i = 0; i < BOARD_HEIGHT; i++) {
    for (int j = 0; j < BOARD_WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
}

// Move Pac-Man
void move_pacman(int direction) {
  // Update the position of Pac-Man
  switch (direction) {
    case UP:
      pacman_y--;
      break;
    case DOWN:
      pacman_y++;
      break;
    case LEFT:
      pacman_x--;
      break;
    case RIGHT:
      pacman_x++;
      break;
  }

  // Wrap around the edges of the board
  if (pacman_x < 0) {
    pacman_x = BOARD_WIDTH - 1;
  } else if (pacman_x >= BOARD_WIDTH) {
    pacman_x = 0;
  }
  if (pacman_y < 0) {
    pacman_y = BOARD_HEIGHT - 1;
  } else if (pacman_y >= BOARD_HEIGHT) {
    pacman_y = 0;
  }

  // Check if Pac-Man has eaten a pellet
  if (board[pacman_y][pacman_x] == PELLET_SYMBOL) {
    board[pacman_y][pacman_x] = " ";
  } else if (board[pacman_y][pacman_x] == POWER_PELLET_SYMBOL) {
    board[pacman_y][pacman_x] = " ";
    // Make the ghosts vulnerable
    for (int i = 0; i < 4; i++) {
      ghost_direction[i] = -1;
    }
  }
}

// Move the ghosts
void move_ghosts() {
  for (int i = 0; i < 4; i++) {
    // Get the next direction of the ghost
    int next_direction = rand() % 4;

    // Check if the ghost can move in the next direction
    if (ghost_direction[i] == -1 || (ghost_direction[i] == next_direction && board[ghost_y[i]][ghost_x[i]] != WALL_SYMBOL)) {
      ghost_direction[i] = next_direction;
    }

    // Update the position of the ghost
    switch (ghost_direction[i]) {
      case UP:
        ghost_y[i]--;
        break;
      case DOWN:
        ghost_y[i]++;
        break;
      case LEFT:
        ghost_x[i]--;
        break;
      case RIGHT:
        ghost_x[i]++;
        break;
    }

    // Wrap around the edges of the board
    if (ghost_x[i] < 0) {
      ghost_x[i] = BOARD_WIDTH - 1;
    } else if (ghost_x[i] >= BOARD_WIDTH) {
      ghost_x[i] = 0;
    }
    if (ghost_y[i] < 0) {
      ghost_y[i] = BOARD_HEIGHT - 1;
    } else if (ghost_y[i] >= BOARD_HEIGHT) {
      ghost_y[i] = 0;
    }

    // Check if the ghost has eaten Pac-Man
    if (ghost_x[i] == pacman_x && ghost_y[i] == pacman_y) {
      game_state = GAME_OVER;
    }
  }
}

// Check if the game is over
int is_game_over() {
  return game_state == GAME_OVER;
}

// Main game loop
int main() {
  // Initialize the game
  init_game();

  // Main game loop
  while (!is_game_over()) {
    // Draw the game board
    draw_board();

    // Get the input from the player
    int direction = getchar();

    // Move Pac-Man
    move_pacman(direction);

    // Move the ghosts
    move_ghosts();
  }

  // Game over
  printf("Game over!\n");

  return 0;
}