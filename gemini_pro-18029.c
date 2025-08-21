//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Define the size of the playing field
#define WIDTH 28
#define HEIGHT 31

// Define the different types of objects in the game
#define WALL '#'
#define PACMAN 'O'
#define GHOST 'G'
#define FOOD '.'

// Define the different directions that Pacman can move
#define UP 'w'
#define DOWN 's'
#define LEFT 'a'
#define RIGHT 'd'

// Define the speed of the game
#define SPEED 200000

// Define the number of ghosts in the game
#define NUM_GHOSTS 4

// Create a struct to represent the game state
typedef struct {
  char grid[HEIGHT][WIDTH];
  int pacman_x;
  int pacman_y;
  int ghosts[NUM_GHOSTS][2];
  int score;
  int lives;
} GameState;

// Initialize the game state
void init_game(GameState *state) {
  // Set the grid to empty
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      state->grid[y][x] = ' ';
    }
  }

  // Create the walls
  for (int y = 0; y < HEIGHT; y++) {
    state->grid[y][0] = WALL;
    state->grid[y][WIDTH - 1] = WALL;
  }
  for (int x = 0; x < WIDTH; x++) {
    state->grid[0][x] = WALL;
    state->grid[HEIGHT - 1][x] = WALL;
  }

  // Place Pacman in the center of the grid
  state->pacman_x = WIDTH / 2;
  state->pacman_y = HEIGHT / 2;

  // Place the ghosts randomly in the grid
  for (int i = 0; i < NUM_GHOSTS; i++) {
    state->ghosts[i][0] = rand() % (WIDTH - 2) + 1;
    state->ghosts[i][1] = rand() % (HEIGHT - 2) + 1;
  }

  // Set the score to 0
  state->score = 0;

  // Set the number of lives to 3
  state->lives = 3;
}

// Draw the game state to the console
void draw_game(GameState *state) {
  // Clear the console
  system("clear");

  // Draw the grid
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", state->grid[y][x]);
    }
    printf("\n");
  }

  // Draw the score and lives
  printf("Score: %d\n", state->score);
  printf("Lives: %d\n", state->lives);
}

// Move Pacman in the specified direction
void move_pacman(GameState *state, char direction) {
  // Check if the direction is valid
  if (direction != UP && direction != DOWN && direction != LEFT && direction != RIGHT) {
    return;
  }

  // Check if the next space is a wall
  int next_x = state->pacman_x;
  int next_y = state->pacman_y;
  switch (direction) {
    case UP:
      next_y--;
      break;
    case DOWN:
      next_y++;
      break;
    case LEFT:
      next_x--;
      break;
    case RIGHT:
      next_x++;
      break;
  }
  if (state->grid[next_y][next_x] == WALL) {
    return;
  }

  // Move Pacman to the next space
  state->grid[state->pacman_y][state->pacman_x] = ' ';
  state->pacman_x = next_x;
  state->pacman_y = next_y;
  state->grid[state->pacman_y][state->pacman_x] = PACMAN;
}

// Move the ghosts randomly
void move_ghosts(GameState *state) {
  for (int i = 0; i < NUM_GHOSTS; i++) {
    // Get the current position of the ghost
    int x = state->ghosts[i][0];
    int y = state->ghosts[i][1];

    // Choose a random direction to move
    int direction = rand() % 4;

    // Check if the next space is a wall
    int next_x = x;
    int next_y = y;
    switch (direction) {
      case UP:
        next_y--;
        break;
      case DOWN:
        next_y++;
        break;
      case LEFT:
        next_x--;
        break;
      case RIGHT:
        next_x++;
        break;
    }
    if (state->grid[next_y][next_x] == WALL) {
      continue;
    }

    // Move the ghost to the next space
    state->grid[y][x] = ' ';
    state->ghosts[i][0] = next_x;
    state->ghosts[i][1] = next_y;
    state->grid[next_y][next_x] = GHOST;
  }
}

// Check if Pacman has eaten all of the food
int has_won(GameState *state) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (state->grid[y][x] == FOOD) {
        return 0;
      }
    }
  }
  return 1;
}

// Check if Pacman has been caught by a ghost
int has_lost(GameState *state) {
  for (int i = 0; i < NUM_GHOSTS; i++) {
    if (state->pacman_x == state->ghosts[i][0] && state->pacman_y == state->ghosts[i][1]) {
      return 1;
    }
  }
  return 0;
}

// Main game loop
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create the game state
  GameState state;
  init_game(&state);

  // Draw the game state to the console
  draw_game(&state);

  // Main game loop
  while (!has_won(&state) && !has_lost(&state)) {
    // Get the input from the user
    char input = getchar();

    // Move Pacman in the specified direction
    move_pacman(&state, input);

    // Move the ghosts
    move_ghosts(&state);

    // Check if Pacman has eaten all of the food
    if (has_won(&state)) {
      printf("You win!\n");
      break;
    }

    // Check if Pacman has been caught by a ghost
    if (has_lost(&state)) {
      printf("You lose!\n");
      break;
    }

    // Draw the game state to the console
    draw_game(&state);

    // Sleep for a short period of time to slow down the game
    usleep(SPEED);
  }

  return 0;
}