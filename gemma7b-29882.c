//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

typedef struct spaceship {
  int x, y;
  char direction;
  int speed;
} spaceship;

spaceship player;
spaceship invaders[10];

void initialize_game() {
  player.x = MAX_WIDTH / 2;
  player.y = MAX_HEIGHT - 1;
  player.direction = 'r';
  player.speed = 5;

  for (int i = 0; i < 10; i++) {
    invaders[i].x = i * 5;
    invaders[i].y = 0;
    invaders[i].direction = 'w';
    invaders[i].speed = 2;
  }
}

void draw_game() {
  system("clear");
  for (int y = 0; y < MAX_HEIGHT; y++) {
    for (int x = 0; x < MAX_WIDTH; x++) {
      if (x == player.x && y == player.y) {
        printf("P");
      } else if (x >= invaders[0].x && x <= invaders[0].x + 9 && y == invaders[0].y) {
        printf("I");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void update_game() {
  switch (player.direction) {
    case 'r':
      player.x++;
      break;
    case 'l':
      player.x--;
      break;
  }

  for (int i = 0; i < 10; i++) {
    switch (invaders[i].direction) {
      case 'w':
        invaders[i].y++;
        break;
      case 'e':
        invaders[i].x++;
        break;
    }

    if (invaders[i].x >= MAX_WIDTH) {
      invaders[i].direction = 's';
    } else if (invaders[i].x <= 0) {
      invaders[i].direction = 'w';
    }
  }
}

int main() {
  initialize_game();

  while (!invaders[0].y == MAX_HEIGHT) {
    draw_game();
    update_game();
    sleep(0.1);
  }

  draw_game();
  printf("Game Over!");

  return 0;
}