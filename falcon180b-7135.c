//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: immersive
#include <stdio.h>

int main() {
  int i, j;

  // prints a triangle of stars
  for (i = 1; i <= 10; ++i) {
    for (j = 1; j <= i; ++j) {
      printf("*");
    }
    printf("\n");
  }

  // prints a diamond of stars
  for (i = 1; i <= 10; ++i) {
    for (j = 1; j <= 10 - i; ++j) {
      printf(" ");
    }
    for (j = 1; j <= 2 * i - 1; ++j) {
      printf("*");
    }
    printf("\n");
  }

  // prints a square of stars
  for (i = 1; i <= 10; ++i) {
    for (j = 1; j <= 10; ++j) {
      printf("*");
    }
    printf("\n");
  }

  // prints a rectangle of stars
  for (i = 1; i <= 10; ++i) {
    for (j = 1; j <= 20; ++j) {
      printf("*");
    }
    printf("\n");
  }

  // prints a pyramid of stars
  for (i = 1; i <= 10; ++i) {
    for (j = 1; j <= i; ++j) {
      printf("*");
    }
    for (j = i - 1; j >= 1; --j) {
      printf("*");
    }
    printf("\n");
  }

  return 0;
}