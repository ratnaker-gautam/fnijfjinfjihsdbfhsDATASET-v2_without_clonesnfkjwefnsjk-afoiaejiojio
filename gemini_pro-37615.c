//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];
int score = 0;
int lives = 3;

void init_grid() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      grid[y][x] = ' ';
    }
  }
}

void draw_grid() {
  printf("\n");
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", grid[y][x]);
    }
    printf("\n");
  }
}

void create_invaders() {
  for (int y = 0; y < 3; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (rand() % 100 < 20) {
        grid[y][x] = 'O';
      }
    }
  }
}

void move_invaders() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (grid[y][x] == 'O') {
        if (rand() % 100 < 50) {
          grid[y][x] = ' ';
          if (x < WIDTH - 1) {
            grid[y][x + 1] = 'O';
          }
        }
      }
    }
  }
}

void fire_invader_bullet() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (grid[y][x] == 'O') {
        if (rand() % 100 < 10) {
          grid[y + 1][x] = '|';
        }
      }
    }
  }
}

void move_bullet() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (grid[y][x] == '|') {
        if (y < HEIGHT - 1) {
          grid[y][x] = ' ';
          grid[y + 1][x] = '|';
        }
      }
    }
  }
}

void check_collisions() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (grid[y][x] == '|' && grid[y + 1][x] == 'P') {
        grid[y][x] = ' ';
        grid[y + 1][x] = ' ';
        score++;
      } else if (grid[y][x] == 'O' && grid[y][x + 1] == 'P') {
        grid[y][x] = ' ';
        grid[y][x + 1] = ' ';
        lives--;
      }
    }
  }
}

void move_player() {
  char input;
  scanf(" %c", &input);
  if (input == 'a' && grid[HEIGHT - 1][0] != 'P') {
    grid[HEIGHT - 1][0] = ' ';
    grid[HEIGHT - 1][1] = 'P';
  } else if (input == 'd' && grid[HEIGHT - 1][WIDTH - 1] != 'P') {
    grid[HEIGHT - 1][WIDTH - 1] = ' ';
    grid[HEIGHT - 1][WIDTH - 2] = 'P';
  }
}

void fire_player_bullet() {
  char input;
  scanf(" %c", &input);
  if (input == ' ') {
    for (int y = HEIGHT - 1; y >= 0; y--) {
      if (grid[y][grid[HEIGHT - 1][0] == 'P' ? 0 : WIDTH - 1] == ' ') {
        grid[y][grid[HEIGHT - 1][0] == 'P' ? 0 : WIDTH - 1] = '^';
        break;
      }
    }
  }
}

int main() {
  srand(time(NULL));
  init_grid();
  create_invaders();
  grid[HEIGHT - 1][WIDTH / 2] = 'P';
  while (lives > 0 && score < 100) {
    draw_grid();
    printf("Score: %d Lives: %d\n", score, lives);
    move_invaders();
    fire_invader_bullet();
    move_bullet();
    check_collisions();
    move_player();
    fire_player_bullet();
  }
  if (lives <= 0) {
    printf("Game Over!\n");
  } else if (score >= 100) {
    printf("You Win!\n");
  }
  return 0;
}