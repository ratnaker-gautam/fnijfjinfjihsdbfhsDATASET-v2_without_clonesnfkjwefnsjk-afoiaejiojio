//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
  int x, y;
  int dx, dy;
  int color;
} Entity;

Entity player;
Entity enemies[100];
int num_enemies = 0;
int score = 0;

void init_game() {
  srand(time(NULL));

  player.x = WIDTH / 2;
  player.y = HEIGHT - 1;
  player.dx = 0;
  player.dy = 0;
  player.color = 0x00FF00;

  for (int i = 0; i < 100; i++) {
    enemies[i].x = rand() % WIDTH;
    enemies[i].y = rand() % (HEIGHT - 1);
    enemies[i].dx = rand() % 3 - 1;
    enemies[i].dy = rand() % 3 - 1;
    enemies[i].color = 0xFF0000;
  }

  num_enemies = 100;
}

void draw_game() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      char c = ' ';
      if (x == player.x && y == player.y) {
        c = '>';
      } else {
        for (int i = 0; i < num_enemies; i++) {
          if (x == enemies[i].x && y == enemies[i].y) {
            c = 'X';
          }
        }
      }
      printf("%c", c);
    }
    printf("\n");
  }
}

void update_game() {
  // Move the player
  player.x += player.dx;
  player.y += player.dy;

  // Wrap the player around the screen
  if (player.x < 0) {
    player.x = WIDTH - 1;
  } else if (player.x >= WIDTH) {
    player.x = 0;
  }
  if (player.y < 0) {
    player.y = HEIGHT - 1;
  } else if (player.y >= HEIGHT) {
    player.y = 0;
  }

  // Move the enemies
  for (int i = 0; i < num_enemies; i++) {
    enemies[i].x += enemies[i].dx;
    enemies[i].y += enemies[i].dy;

    // Wrap the enemies around the screen
    if (enemies[i].x < 0) {
      enemies[i].x = WIDTH - 1;
    } else if (enemies[i].x >= WIDTH) {
      enemies[i].x = 0;
    }
    if (enemies[i].y < 0) {
      enemies[i].y = HEIGHT - 1;
    } else if (enemies[i].y >= HEIGHT) {
      enemies[i].y = 0;
    }
  }

  // Check for collisions
  for (int i = 0; i < num_enemies; i++) {
    if (player.x == enemies[i].x && player.y == enemies[i].y) {
      score++;
      num_enemies--;
      for (int j = i; j < num_enemies; j++) {
        enemies[j] = enemies[j + 1];
      }
    }
  }
}

int main() {
  init_game();

  while (num_enemies > 0) {
    draw_game();
    update_game();
  }

  printf("Game over!\n");
  printf("Score: %d\n", score);

  return 0;
}