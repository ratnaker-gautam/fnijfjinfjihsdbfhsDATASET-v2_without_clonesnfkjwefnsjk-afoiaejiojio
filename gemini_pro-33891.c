//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31
#define PACMAN '0'
#define GHOST '@'
#define WALL '#'
#define FOOD '.'

char map[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghost_x[4], ghost_y[4];
int score;
int lives;

void init_game() {
  // Initialize the map
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
        map[i][j] = WALL;
      } else {
        map[i][j] = FOOD;
      }
    }
  }

  // Initialize Pac-Man
  pacman_x = WIDTH / 2;
  pacman_y = HEIGHT / 2;

  // Initialize the ghosts
  for (int i = 0; i < 4; i++) {
    ghost_x[i] = rand() % (WIDTH - 2) + 1;
    ghost_y[i] = rand() % (HEIGHT - 2) + 1;
  }

  // Initialize the score and lives
  score = 0;
  lives = 3;
}

void draw_game() {
  // Clear the screen
  system("clear");

  // Draw the map
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }

  // Draw Pac-Man
  map[pacman_y][pacman_x] = PACMAN;

  // Draw the ghosts
  for (int i = 0; i < 4; i++) {
    map[ghost_y[i]][ghost_x[i]] = GHOST;
  }

  // Draw the score and lives
  printf("Score: %d\n", score);
  printf("Lives: %d\n", lives);
}

void move_pacman(int dx, int dy) {
  // Check if the move is valid
  if (map[pacman_y + dy][pacman_x + dx] != WALL) {
    // Move Pac-Man
    pacman_x += dx;
    pacman_y += dy;

    // Check if Pac-Man ate any food
    if (map[pacman_y][pacman_x] == FOOD) {
      score++;
      map[pacman_y][pacman_x] = ' ';
    }
  }
}

void move_ghosts() {
  for (int i = 0; i < 4; i++) {
    // Choose a random direction
    int dx = rand() % 3 - 1;
    int dy = rand() % 3 - 1;

    // Check if the move is valid
    if (map[ghost_y[i] + dy][ghost_x[i] + dx] != WALL) {
      // Move the ghost
      ghost_x[i] += dx;
      ghost_y[i] += dy;
    }

    // Check if the ghost ate Pac-Man
    if (ghost_x[i] == pacman_x && ghost_y[i] == pacman_y) {
      lives--;
      init_game();
    }
  }
}

int main() {
  // Initialize the game
  init_game();

  // Draw the game
  draw_game();

  // Main game loop
  while (lives > 0) {
    // Get the player's input
    char input = getchar();

    // Move Pac-Man
    switch (input) {
      case 'w':
        move_pacman(0, -1);
        break;
      case 's':
        move_pacman(0, 1);
        break;
      case 'a':
        move_pacman(-1, 0);
        break;
      case 'd':
        move_pacman(1, 0);
        break;
    }

    // Move the ghosts
    move_ghosts();

    // Draw the game
    draw_game();
  }

  // Game over
  printf("Game over!\n");

  return 0;
}