//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
  int x, y;
  int dx, dy;
  int alive;
} Invader;

typedef struct {
  int x, y;
} Player;

typedef struct {
  int x, y;
} Bullet;

Invader invaders[50];
Player player;
Bullet bullet;

void init_invaders() {
  for (int i = 0; i < 50; i++) {
    invaders[i].x = 10 + rand() % (WIDTH - 20);
    invaders[i].y = 5 + rand() % (HEIGHT - 10);
    invaders[i].dx = 1;
    invaders[i].dy = 1;
    invaders[i].alive = 1;
  }
}

void init_player() {
  player.x = WIDTH / 2;
  player.y = HEIGHT - 2;
}

void init_bullet() {
  bullet.x = -1;
  bullet.y = -1;
}

void draw_invaders() {
  for (int i = 0; i < 50; i++) {
    if (invaders[i].alive) {
      printf("👾");
    }
  }
}

void draw_player() {
  printf("🚀");
}

void draw_bullet() {
  if (bullet.x >= 0 && bullet.y >= 0) {
    printf("⚫");
  }
}

void move_invaders() {
  for (int i = 0; i < 50; i++) {
    if (invaders[i].alive) {
      invaders[i].x += invaders[i].dx;
      invaders[i].y += invaders[i].dy;

      if (invaders[i].x <= 0 || invaders[i].x >= WIDTH) {
        invaders[i].dx *= -1;
      }

      if (invaders[i].y <= 0 || invaders[i].y >= HEIGHT) {
        invaders[i].dy *= -1;
      }
    }
  }
}

void move_player(int direction) {
  player.x += direction;

  if (player.x <= 0) {
    player.x = 0;
  }

  if (player.x >= WIDTH) {
    player.x = WIDTH;
  }
}

void move_bullet() {
  if (bullet.x >= 0 && bullet.y >= 0) {
    bullet.y--;

    if (bullet.y <= 0) {
      init_bullet();
    }
  }
}

void fire_bullet() {
  if (bullet.x == -1 && bullet.y == -1) {
    bullet.x = player.x;
    bullet.y = player.y;
  }
}

void check_collisions() {
  for (int i = 0; i < 50; i++) {
    if (invaders[i].alive && bullet.x >= invaders[i].x && bullet.x <= invaders[i].x + 2 && bullet.y >= invaders[i].y && bullet.y <= invaders[i].y + 2) {
      invaders[i].alive = 0;
      init_bullet();
    }
  }
}

void print_score() {
  printf("Score: 0");
}

int main() {
  srand(time(NULL));

  init_invaders();
  init_player();
  init_bullet();

  while (1) {
    system("clear");

    draw_invaders();
    draw_player();
    draw_bullet();
    print_score();

    move_invaders();
    move_bullet();

    check_collisions();

    int c = getchar();

    switch (c) {
      case 'a':
        move_player(-1);
        break;

      case 'd':
        move_player(1);
        break;

      case ' ':
        fire_bullet();
        break;

      case 'q':
        exit(0);
        break;
    }

    usleep(50000);
  }

  return 0;
}