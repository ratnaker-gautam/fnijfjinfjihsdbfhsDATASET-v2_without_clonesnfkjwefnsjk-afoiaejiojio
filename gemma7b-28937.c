//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

int main() {
  int a = 4, b = 2, c = 6, d = 8, e = 10, f = 3;
  float g = 3.14f, h = 2.5f, i = 1.2f;

  switch (a) {
    case 4:
      printf("a is 4\n");
      break;
    case 5:
      printf("a is 5\n");
      break;
    default:
      printf("a is not 4 or 5\n");
  }

  switch (b) {
    case 2:
      printf("b is 2\n");
      break;
    case 3:
      printf("b is 3\n");
      break;
    default:
      printf("b is not 2 or 3\n");
  }

  if (c > d) {
    printf("c is greater than d\n");
  } else {
    printf("c is not greater than d\n");
  }

  switch (e) {
    case 10:
      printf("e is 10\n");
      break;
    case 11:
      printf("e is 11\n");
      break;
    default:
      printf("e is not 10 or 11\n");
  }

  if (f == 3) {
    printf("f is equal to 3\n");
  } else {
    printf("f is not equal to 3\n");
  }

  printf("g is %.2f\n", g);
  printf("h is %.2f\n", h);
  printf("i is %.2f\n", i);

  return 0;
}