//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define N 5

void draw_tree(int depth) {
  if (depth == 0) {
    printf("Root\n");
    return;
  }

  for (int i = 0; i < N; i++) {
    if (depth == 1) {
      printf("  ");
    } else {
      printf("   ");
    }

    draw_tree(depth - 1);

    if (depth == 1) {
      printf("  ");
    } else {
      printf("   ");
    }
  }
}

int main() {
  int choice;

  printf("Welcome to the Recursive Artistic Program!\n");

  do {
    printf("Choose an option (1 for draw tree, 2 for recursive fibonacci):\n");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        draw_tree(N);
        break;

      case 2:
        recursive_fibonacci(N);
        break;

      default:
        printf("Invalid input. Please try again.\n");
        break;
    }
  } while (1);

  return 0;
}

void recursive_fibonacci(int n) {
  if (n == 0) {
    return;
  }

  int a = 1, b = 1, c = 0;

  for (int i = 0; i < n; i++) {
    c = a + b;
    a = b;
    b = c;

    if (i % 2 == 0) {
      a = b;
      b = c;
      c = a + b;
    }
  }

  printf("Fibonacci sequence up to %d: %d %d %d\n", n, a, b, c);
}