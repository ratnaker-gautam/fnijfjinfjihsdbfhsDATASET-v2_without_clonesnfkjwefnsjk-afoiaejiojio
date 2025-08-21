//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#define FPS 60
#define MAX_INVADERS 100
#define MAX_BULLETS 100

typedef struct {
  int x, y;
  int dx, dy;
  int health;
} Invader;

typedef struct {
  int x, y;
  int dx, dy;
  int damage;
} Bullet;

Invader invaders[MAX_INVADERS];
Bullet bullets[MAX_BULLETS];
int num_invaders, num_bullets;

void init_game() {
  srand(time(NULL));
  for (int i = 0; i < MAX_INVADERS; i++) {
    invaders[i].x = rand() % 640;
    invaders[i].y = rand() % 480;
    invaders[i].dx = 1 + rand() % 2;
    invaders[i].dy = 1 + rand() % 2;
    invaders[i].health = 1;
  }
  num_invaders = MAX_INVADERS;
  num_bullets = 0;
}

void update_game() {
  // Update invaders
  for (int i = 0; i < num_invaders; i++) {
    invaders[i].x += invaders[i].dx;
    invaders[i].y += invaders[i].dy;
    if (invaders[i].x < 0 || invaders[i].x > 640) {
      invaders[i].dx *= -1;
    }
    if (invaders[i].y < 0 || invaders[i].y > 480) {
      invaders[i].dy *= -1;
    }
  }

  // Update bullets
  for (int i = 0; i < num_bullets; i++) {
    bullets[i].x += bullets[i].dx;
    bullets[i].y += bullets[i].dy;
    if (bullets[i].x < 0 || bullets[i].x > 640 || bullets[i].y < 0 || bullets[i].y > 480) {
      bullets[i].dx = 0;
      bullets[i].dy = 0;
    }
  }

  // Collision detection
  for (int i = 0; i < num_bullets; i++) {
    for (int j = 0; j < num_invaders; j++) {
      if (bullets[i].x >= invaders[j].x && bullets[i].x <= invaders[j].x + 32 &&
          bullets[i].y >= invaders[j].y && bullets[i].y <= invaders[j].y + 32) {
        invaders[j].health -= bullets[i].damage;
        if (invaders[j].health <= 0) {
          invaders[j].x = -100;
          invaders[j].y = -100;
          num_invaders--;
        }
        bullets[i].dx = 0;
        bullets[i].dy = 0;
      }
    }
  }
}

void draw_game() {
  // Clear the screen
  printf("\033[2J");

  // Draw invaders
  for (int i = 0; i < num_invaders; i++) {
    printf("\033[%d;%dH██", invaders[i].y, invaders[i].x);
  }

  // Draw bullets
  for (int i = 0; i < num_bullets; i++) {
    printf("\033[%d;%dH██", bullets[i].y, bullets[i].x);
  }

  // Update score
  printf("\033[0;0H Score: %d", MAX_INVADERS - num_invaders);
}

int main() {
  init_game();
  
  clock_t start_time = clock();
  clock_t end_time;
  
  while (num_invaders > 0) {
    end_time = clock();
    if (end_time - start_time >= (int)(1.0 / FPS * CLOCKS_PER_SEC)) {
      update_game();
      draw_game();
      start_time = end_time;
    }
  }
  
  printf("\033[0;0H Game over! You win!\n");
  return 0;
}