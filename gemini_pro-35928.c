//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

#define PLAYER_X 40
#define PLAYER_Y 22

#define ENEMY_WIDTH 5
#define ENEMY_HEIGHT 2
#define ENEMY_COUNT 10

#define BULLET_WIDTH 1
#define BULLET_HEIGHT 1

#define GAME_OVER 0

int player_x = PLAYER_X;
int player_y = PLAYER_Y;

int enemy_x[ENEMY_COUNT];
int enemy_y[ENEMY_COUNT];

int bullet_x = -1;
int bullet_y = -1;

int score = 0;

int main() {
  srand(time(NULL));

  for (int i = 0; i < ENEMY_COUNT; i++) {
    enemy_x[i] = rand() % (WIDTH - ENEMY_WIDTH);
    enemy_y[i] = rand() % (HEIGHT - ENEMY_HEIGHT);
  }

  while (1) {
    system("clear");

    // Draw the player
    for (int i = 0; i < PLAYER_Y; i++) {
      printf("\n");
    }
    for (int i = 0; i < PLAYER_X; i++) {
      printf(" ");
    }
    printf("^");
    for (int i = PLAYER_X + 1; i < WIDTH; i++) {
      printf(" ");
    }

    // Draw the enemies
    for (int i = 0; i < ENEMY_COUNT; i++) {
      for (int j = 0; j < enemy_y[i]; j++) {
        printf("\n");
      }
      for (int j = 0; j < enemy_x[i]; j++) {
        printf(" ");
      }
      printf("[]");
      for (int j = enemy_x[i] + ENEMY_WIDTH; j < WIDTH; j++) {
        printf(" ");
      }
    }

    // Draw the bullet
    if (bullet_x >= 0 && bullet_y >= 0) {
      for (int i = 0; i < bullet_y; i++) {
        printf("\n");
      }
      for (int i = 0; i < bullet_x; i++) {
        printf(" ");
      }
      printf("|");
      for (int i = bullet_x + BULLET_WIDTH; i < WIDTH; i++) {
        printf(" ");
      }
    }

    // Handle input
    char input = getchar();
    switch (input) {
      case 'a':
        if (player_x > 0) {
          player_x--;
        }
        break;
      case 'd':
        if (player_x < WIDTH - 1) {
          player_x++;
        }
        break;
      case 'w':
        if (bullet_x < 0) {
          bullet_x = player_x;
          bullet_y = player_y - 1;
        }
        break;
    }

    // Update the game state
    for (int i = 0; i < ENEMY_COUNT; i++) {
      if (enemy_y[i] < HEIGHT - ENEMY_HEIGHT) {
        enemy_y[i]++;
      } else {
        enemy_y[i] = 0;
        enemy_x[i] = rand() % (WIDTH - ENEMY_WIDTH);
      }
    }

    if (bullet_y >= 0) {
      bullet_y--;
    }

    // Check for collisions
    for (int i = 0; i < ENEMY_COUNT; i++) {
      if (bullet_x >= enemy_x[i] && bullet_x < enemy_x[i] + ENEMY_WIDTH && bullet_y >= enemy_y[i] && bullet_y < enemy_y[i] + ENEMY_HEIGHT) {
        score++;
        enemy_y[i] = 0;
        enemy_x[i] = rand() % (WIDTH - ENEMY_WIDTH);
        bullet_x = -1;
        bullet_y = -1;
      }
    }

    if (bullet_y < 0) {
      bullet_x = -1;
      bullet_y = -1;
    }

    // Check for game over
    for (int i = 0; i < ENEMY_COUNT; i++) {
      if (enemy_y[i] >= player_y) {
        printf("Game over! Score: %d\n", score);
        return GAME_OVER;
      }
    }
  }

  return 0;
}