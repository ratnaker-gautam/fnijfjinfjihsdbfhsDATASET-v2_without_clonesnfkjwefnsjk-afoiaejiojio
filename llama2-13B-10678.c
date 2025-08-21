//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIDE 5

void draw_triangle(void) {
  int i, j, k;
  for (i = 0; i < SIDE; i++) {
    for (j = 0; j < SIDE; j++) {
      for (k = 0; k < SIDE; k++) {
        if (i == j && j == k) {
          printf("O");
        } else if (i == j || j == k || k == i) {
          printf("L");
        } else {
          printf(" ");
        }
      }
      printf("\n");
    }
  }
}

void draw_square(void) {
  int i, j;
  for (i = 0; i < SIDE; i++) {
    for (j = 0; j < SIDE; j++) {
      if (i == j) {
        printf("O");
      } else {
        printf("L");
      }
    }
    printf("\n");
  }
}

void draw_pentagon(void) {
  int i, j, k;
  for (i = 0; i < SIDE; i++) {
    for (j = 0; j < SIDE; j++) {
      for (k = 0; k < SIDE; k++) {
        if (i == j && j == k && k == i) {
          printf("O");
        } else if (i == j || j == k || k == i) {
          printf("L");
        } else {
          printf(" ");
        }
      }
      printf("\n");
    }
  }
}

int main(void) {
  srand(time(NULL));
  switch (rand() % 3) {
    case 0:
      draw_triangle();
      break;
    case 1:
      draw_square();
      break;
    case 2:
      draw_pentagon();
      break;
    default:
      printf("Random shape chosen: %d\n", rand() % 3);
      break;
  }
  return 0;
}