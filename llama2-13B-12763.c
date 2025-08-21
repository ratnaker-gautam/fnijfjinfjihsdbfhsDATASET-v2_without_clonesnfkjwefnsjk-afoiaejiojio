//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

void draw_grid(int width, int height) {
  int i, j;
  for (i = 0; i < width; i++) {
    for (j = 0; j < height; j++) {
      printf(" ");
    }
    printf("\n");
  }
}

void draw_star(int x, int y, int size) {
  int i, j;
  for (i = 0; i < size; i++) {
    for (j = 0; j < size; j++) {
      if (i == j) {
        printf("*");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void draw_heart(int x, int y, int size) {
  int i, j;
  for (i = 0; i < size; i++) {
    for (j = 0; j < size; j++) {
      if (i == j) {
        printf("_");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void draw_rose(int x, int y, int size) {
  int i, j;
  for (i = 0; i < size; i++) {
    for (j = 0; j < size; j++) {
      if (i == j) {
        printf("O");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  int width = rand() % MAX_WIDTH + 1;
  int height = rand() % MAX_HEIGHT + 1;

  draw_grid(width, height);

  int x = rand() % width;
  int y = rand() % height;
  int size = rand() % 3 + 1;

  switch (size) {
    case 1:
      draw_star(x, y, size);
      break;
    case 2:
      draw_heart(x, y, size);
      break;
    case 3:
      draw_rose(x, y, size);
      break;
    default:
      printf("Invalid size\n");
      return 1;
  }

  return 0;
}