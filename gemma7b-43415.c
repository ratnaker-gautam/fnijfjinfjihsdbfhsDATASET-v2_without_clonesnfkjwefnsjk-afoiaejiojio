//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

#define LEFT_BOUND 0
#define RIGHT_BOUND MAX_WIDTH - 1
#define TOP_BOUND 0
#define BOTTOM_BOUND MAX_HEIGHT - 1

#define PLAYER_WIDTH 5
#define PLAYER_HEIGHT 3

#define BULLET_WIDTH 3
#define BULLET_HEIGHT 1

typedef struct Ship {
  int x;
  int y;
  int direction;
  int speed;
  int lives;
} Ship;

typedef struct Bullet {
  int x;
  int y;
  int direction;
  int speed;
} Bullet;

Ship player;
Bullet bullets[100];

void initialize_game() {
  // Initialize player
  player.x = RIGHT_BOUND / 2;
  player.y = BOTTOM_BOUND;
  player.direction = 1;
  player.speed = 5;
  player.lives = 3;

  // Initialize bullets
  for (int i = 0; i < 100; i++) {
    bullets[i].x = -1;
    bullets[i].y = -1;
  }
}

void move_player() {
  switch (player.direction) {
    case 1:
      player.x++;
      break;
    case 2:
      player.x--;
      break;
    case 3:
      player.y--;
      break;
    case 4:
      player.y++;
      break;
  }

  if (player.x < LEFT_BOUND) {
    player.direction = 2;
  } else if (player.x > RIGHT_BOUND) {
    player.direction = 1;
  }

  if (player.y < TOP_BOUND) {
    player.direction = 4;
  } else if (player.y > BOTTOM_BOUND) {
    player.direction = 3;
  }
}

void shoot_bullet() {
  for (int i = 0; i < 100; i++) {
    if (bullets[i].x == -1) {
      bullets[i].x = player.x;
      bullets[i].y = player.y;
      bullets[i].direction = player.direction;
      bullets[i].speed = 10;
      return;
    }
  }

  printf("No bullets available!\n");
}

void update_bullets() {
  for (int i = 0; i < 100; i++) {
    switch (bullets[i].direction) {
      case 1:
        bullets[i].x++;
        break;
      case 2:
        bullets[i].x--;
        break;
      case 3:
        bullets[i].y--;
        break;
      case 4:
        bullets[i].y++;
        break;
    }

    if (bullets[i].x < LEFT_BOUND || bullets[i].x > RIGHT_BOUND) {
      bullets[i].direction = 2;
    }

    if (bullets[i].y < TOP_BOUND || bullets[i].y > BOTTOM_BOUND) {
      bullets[i].direction = 4;
    }
  }
}

void draw_game() {
  // Draw player
  for (int i = 0; i < PLAYER_HEIGHT; i++) {
    for (int j = 0; j < PLAYER_WIDTH; j++) {
      printf("%c", '*');
    }
    printf("\n");
  }

  // Draw bullets
  for (int i = 0; i < 100; i++) {
    if (bullets[i].x != -1 && bullets[i].y != -1) {
      printf("%c", '.');
    }
  }
}

int main() {
  initialize_game();

  // Game loop
  while (player.lives > 0) {
    move_player();
    shoot_bullet();
    update_bullets();
    draw_game();

    // Sleep for a bit
    sleep(0.1);
  }

  // Game over
  printf("Game over!\n");

  return 0;
}