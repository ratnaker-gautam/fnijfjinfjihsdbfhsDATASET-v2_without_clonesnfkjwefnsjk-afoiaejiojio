//GEMINI-pro DATASET v1.0 Category: Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Constants
#define WIDTH 80
#define HEIGHT 60
#define MAX_PLAYERS 4
#define MAX_BULLETS 100

// Global variables
char grid[HEIGHT][WIDTH];
int players[MAX_PLAYERS][2];
int bullets[MAX_BULLETS][2];
int num_players;
int num_bullets;

// Function prototypes
void initialize_game();
void display_grid();
void move_players();
void move_bullets();
void check_collisions();
bool is_game_over();

// Main function
int main() {
  // Initialize the game
  initialize_game();

  // Game loop
  while (!is_game_over()) {
    // Display the grid
    display_grid();

    // Move the players
    move_players();

    // Move the bullets
    move_bullets();

    // Check for collisions
    check_collisions();
  }

  // Game over
  printf("Game over!\n");

  return 0;
}

// Function definitions

// Initialize the game
void initialize_game() {
  // Reset the grid
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }

  // Reset the players
  num_players = 0;
  for (int i = 0; i < MAX_PLAYERS; i++) {
    players[i][0] = -1;
    players[i][1] = -1;
  }

  // Reset the bullets
  num_bullets = 0;
  for (int i = 0; i < MAX_BULLETS; i++) {
    bullets[i][0] = -1;
    bullets[i][1] = -1;
  }

  // Add the players
  players[0][0] = WIDTH / 2;
  players[0][1] = HEIGHT / 2;
  num_players = 1;
}

// Display the grid
void display_grid() {
  // Clear the screen
  system("clear");

  // Draw the grid
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

// Move the players
void move_players() {
  // Get the input from the players
  for (int i = 0; i < num_players; i++) {
    char input = getchar();

    // Move the player
    switch (input) {
      case 'w':
        players[i][1]--;
        break;
      case 'a':
        players[i][0]--;
        break;
      case 's':
        players[i][1]++;
        break;
      case 'd':
        players[i][0]++;
        break;
    }
  }
}

// Move the bullets
void move_bullets() {
  // Move the bullets
  for (int i = 0; i < num_bullets; i++) {
    bullets[i][1]--;
  }
}

// Check for collisions
void check_collisions() {
  // Check for collisions between the players and the bullets
  for (int i = 0; i < num_players; i++) {
    for (int j = 0; j < num_bullets; j++) {
      if (players[i][0] == bullets[j][0] && players[i][1] == bullets[j][1]) {
        // Collision!
        players[i][0] = -1;
        players[i][1] = -1;
        num_players--;
        bullets[j][0] = -1;
        bullets[j][1] = -1;
        num_bullets--;
      }
    }
  }

  // Check for collisions between the bullets and the walls
  for (int i = 0; i < num_bullets; i++) {
    if (bullets[i][1] < 0 || bullets[i][1] >= HEIGHT) {
      // Collision!
      bullets[i][0] = -1;
      bullets[i][1] = -1;
      num_bullets--;
    }
  }
}

// Check if the game is over
bool is_game_over() {
  // Check if there are any players left
  if (num_players == 0) {
    return true;
  }

  // Check if there are any bullets left
  if (num_bullets == 0) {
    return true;
  }

  // The game is not over
  return false;
}