//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: happy
#include <stdio.h>

int main() {
  int i, j, k;

  for (i = 0; i < 5; i++) {
    for (j = 0; j < i + 1; j++) {
      printf("*");
    }
    printf("\n");
  }
  for (i = 5; i >= 0; i--) {
    for (j = 0; j < i; j++) {
      printf("*");
    }
    printf("\n");
  }

  for (i = 0; i < 5; i++) {
    for (j = 0; j < i; j++) {
      printf(" ");
    }
    for (k = 0; k < 5 - i; k++) {
      printf("*");
    }
    printf("\n");
  }

  for (i = 5; i >= 0; i--) {
    for (j = 0; j < i; j++) {
      printf(" ");
    }
    for (k = 0; k < 5 - i; k++) {
      printf("*");
    }
    printf("\n");
  }

  for (i = 0; i < 5; i++) {
    for (j = 0; j < i + 1; j++) {
      printf("*");
    }
    for (k = 0; k < 5 - i - 1; k++) {
      printf(" ");
    }
    for (j = 0; j < i + 1; j++) {
      printf("*");
    }
    printf("\n");
  }

  for (i = 5; i >= 0; i--) {
    for (j = 0; j < i + 1; j++) {
      printf("*");
    }
    for (k = 0; k < 5 - i - 1; k++) {
      printf(" ");
    }
    for (j = 0; j < i + 1; j++) {
      printf("*");
    }
    printf("\n");
  }

  for (i = 0; i < 5; i++) {
    for (j = 0; j < i; j++) {
      printf(" ");
    }
    for (k = 0; k < 5 - i; k++) {
      printf("*");
    }
    for (j = 0; j < i; j++) {
      printf(" ");
    }
    for (k = 0; k < 5 - i; k++) {
      printf("*");
    }
    printf("\n");
  }

  printf("\n:)");

  return 0;
}