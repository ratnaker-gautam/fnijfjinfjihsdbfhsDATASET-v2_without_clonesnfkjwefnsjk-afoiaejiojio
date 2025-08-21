//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The player's position
int px, py;
// The player's health
int health;
// The player's score
int score;
// The level
int level;
// The game board
char board[HEIGHT][WIDTH];

// Initialize the game
void init() {
  // Set the player's position
  px = WIDTH / 2;
  py = HEIGHT / 2;
  // Set the player's health
  health = 100;
  // Set the player's score
  score = 0;
  // Set the level
  level = 1;
  // Clear the game board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      board[i][j] = ' ';
    }
  }
}

// Draw the game
void draw() {
  // Clear the screen
  printf("\033[2J");
  // Draw the game board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", board[i][j]);
    }
    printf("\n");
  }
  // Draw the player
  printf("\033[%d;%dH", py + 1, px + 1);
  printf("@");
  // Draw the health bar
  printf("\033[%d;%dH", HEIGHT + 1, 1);
  printf("Health: %d", health);
  // Draw the score
  printf("\033[%d;%dH", HEIGHT + 1, WIDTH - 10);
  printf("Score: %d", score);
  // Draw the level
  printf("\033[%d;%dH", HEIGHT + 1, WIDTH - 20);
  printf("Level: %d", level);
}

// Update the game
void update() {
  // Get the player's input
  char input = getchar();
  // Move the player
  switch (input) {
    case 'w':
      py--;
      break;
    case 's':
      py++;
      break;
    case 'a':
      px--;
      break;
    case 'd':
      px++;
      break;
  }
  // Check for collisions
  if (board[py][px] == 'E') {
    // The player has reached the exit
    level++;
    init();
  } else if (board[py][px] == 'M') {
    // The player has hit a monster
    health -= 10;
  }
  // Check if the player has died
  if (health <= 0) {
    printf("Game over!\n");
    exit(0);
  }
}

// Main game loop
int main() {
  // Initialize the game
  init();
  // Draw the game
  draw();
  // Update the game
  while (1) {
    update();
    draw();
  }
  return 0;
}