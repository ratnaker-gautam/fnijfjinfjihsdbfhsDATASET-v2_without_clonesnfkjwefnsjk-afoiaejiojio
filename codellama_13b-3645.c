//Code Llama-13B DATASET v1.0 Category: Procedural Space Adventure ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SHAPES 5
#define MAX_POINTS 100

struct shape {
  int type;
  int points[MAX_POINTS];
};

void generate_shape(struct shape* shape, int type) {
  int i;
  int x, y;

  shape->type = type;

  for (i = 0; i < MAX_POINTS; i++) {
    x = rand() % 100;
    y = rand() % 100;
    shape->points[i] = x * 100 + y;
  }
}

void print_shape(struct shape* shape) {
  int i;

  switch (shape->type) {
    case 1:
      printf("Shape: Circle\n");
      break;
    case 2:
      printf("Shape: Square\n");
      break;
    case 3:
      printf("Shape: Triangle\n");
      break;
    case 4:
      printf("Shape: Rectangle\n");
      break;
    case 5:
      printf("Shape: Ellipse\n");
      break;
    default:
      printf("Shape: Unknown\n");
  }

  for (i = 0; i < MAX_POINTS; i++) {
    printf("%d, %d\n", shape->points[i] / 100, shape->points[i] % 100);
  }
}

int main() {
  int i;
  struct shape shapes[MAX_SHAPES];

  srand(time(NULL));

  for (i = 0; i < MAX_SHAPES; i++) {
    generate_shape(&shapes[i], rand() % 5 + 1);
  }

  for (i = 0; i < MAX_SHAPES; i++) {
    print_shape(&shapes[i]);
  }

  return 0;
}