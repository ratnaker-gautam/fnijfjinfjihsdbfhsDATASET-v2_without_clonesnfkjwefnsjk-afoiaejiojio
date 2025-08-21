//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

#define PAC_MAN_SIZE 5
#define FOOD_SIZE 3

int map[WIDTH][HEIGHT];
int pac_man_x = 0;
int pac_man_y = 0;
int food_x = 0;
int food_y = 0;

void draw_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c ", map[x][y]);
    }
    printf("\n");
  }
}

void move_pac_man(char direction) {
  switch (direction) {
    case 'w':
      pac_man_y--;
      break;
    case 'a':
      pac_man_x--;
      break;
    case 's':
      pac_man_y++;
      break;
    case 'd':
      pac_man_x++;
      break;
  }

  if (map[pac_man_x][pac_man_y] == 1) {
    pac_man_x = pac_man_x - 1;
    pac_man_y = pac_man_y - 1;
  }
}

void place_food() {
  food_x = rand() % WIDTH;
  food_y = rand() % HEIGHT;

  while (map[food_x][food_y] != 0) {
    food_x = rand() % WIDTH;
    food_y = rand() % HEIGHT;
  }
}

int main() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      map[i][j] = 0;
    }
  }

  map[pac_man_x][pac_man_y] = 2;
  place_food();

  draw_map();

  char direction;

  while (1) {
    printf("Enter direction (w, a, s, d): ");
    scanf("%c", &direction);

    move_pac_man(direction);

    draw_map();

    if (pac_man_x == food_x && pac_man_y == food_y) {
      place_food();
    }
  }

  return 0;
}