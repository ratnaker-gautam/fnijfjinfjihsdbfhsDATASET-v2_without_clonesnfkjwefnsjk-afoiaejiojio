//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PAC_MAN_WIDTH 4
#define PAC_MAN_HEIGHT 4

#define FOOD_WIDTH 2
#define FOOD_HEIGHT 2

#define BORDER_WIDTH 2

typedef struct PacMan {
  int x;
  int y;
  int direction;
  int speed;
} PacMan;

typedef struct Food {
  int x;
  int y;
} Food;

PacMan pac_man;
Food food;

void draw_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      if (x == food.x && y == food.y) {
        printf("F");
      } else if (x == pac_man.x && y == pac_man.y) {
        printf("P");
      } else if (x == BORDER_WIDTH || x == MAP_WIDTH - BORDER_WIDTH) {
        printf("|");
      } else if (y == BORDER_WIDTH || y == MAP_HEIGHT - BORDER_WIDTH) {
        printf("|");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void move_pac_man() {
  switch (pac_man.direction) {
    case 0:
      pac_man.x--;
      break;
    case 1:
      pac_man.x++;
      break;
    case 2:
      pac_man.y--;
      break;
    case 3:
      pac_man.y++;
      break;
  }
}

void eat_food() {
  if (pac_man.x == food.x && pac_man.y == food.y) {
    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;
  }
}

int main() {
  pac_man.x = 5;
  pac_man.y = 5;
  pac_man.direction = 0;
  pac_man.speed = 2;

  food.x = rand() % MAP_WIDTH;
  food.y = rand() % MAP_HEIGHT;

  draw_map();

  while (1) {
    move_pac_man();
    draw_map();
    eat_food();

    if (pac_man.x == BORDER_WIDTH || pac_man.x == MAP_WIDTH - BORDER_WIDTH) {
      pac_man.direction = (pac_man.direction + 1) % 4;
    }

    if (pac_man.y == BORDER_WIDTH || pac_man.y == MAP_HEIGHT - BORDER_WIDTH) {
      pac_man.direction = (pac_man.direction + 1) % 4;
    }

    sleep(pac_man.speed);
  }

  return 0;
}