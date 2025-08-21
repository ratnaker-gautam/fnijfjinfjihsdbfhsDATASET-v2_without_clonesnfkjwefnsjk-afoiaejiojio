//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Game data
int map[HEIGHT][WIDTH];
int player_x, player_y;
int score;

// Initialize the game
void init_game() {
  // Initialize the map
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      map[i][j] = 0;
    }
  }

  // Place the player in the center of the map
  player_x = WIDTH / 2;
  player_y = HEIGHT / 2;

  // Set the score to 0
  score = 0;
}

// Draw the game
void draw_game() {
  // Clear the screen
  system("clear");

  // Draw the map
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (map[i][j] == 0) {
        printf(" ");
      } else if (map[i][j] == 1) {
        printf("*");
      } else if (map[i][j] == 2) {
        printf("P");
      }
    }
    printf("\n");
  }

  // Draw the score
  printf("Score: %d\n", score);
}

// Update the game logic
void update_game() {
  // Get the player's input
  char input = getchar();

  // Move the player based on the input
  if (input == 'w') {
    player_y--;
  } else if (input == 'a') {
    player_x--;
  } else if (input == 's') {
    player_y++;
  } else if (input == 'd') {
    player_x++;
  }

  // Check if the player has hit a wall
  if (player_x < 0 || player_x >= WIDTH || player_y < 0 || player_y >= HEIGHT) {
    printf("Game over!\n");
    exit(0);
  }

  // Check if the player has eaten a star
  if (map[player_y][player_x] == 1) {
    score++;
    map[player_y][player_x] = 0;
  }

  // Spawn a new star
  srand(time(NULL));
  int star_x = rand() % WIDTH;
  int star_y = rand() % HEIGHT;
  map[star_y][star_x] = 1;
}

// Main game loop
int main() {
  // Initialize the game
  init_game();

  // Game loop
  while (1) {
    // Draw the game
    draw_game();

    // Update the game logic
    update_game();
  }

  return 0;
}