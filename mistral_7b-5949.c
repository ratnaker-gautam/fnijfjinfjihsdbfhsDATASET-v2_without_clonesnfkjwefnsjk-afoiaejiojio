//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>

#define WIDTH 7
#define HEIGHT 7
#define MAGIC_SQUARE_SIZE (WIDTH * HEIGHT)
#define OFFSET 40

int main(void) {
  uint32_t magic_square[WIDTH][HEIGHT];
  int i, j, n, temp;
  char *title = "7x7 MAGIC SQUARE - Linus Torvalds Style";

  // Initialize magic square
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      n = i * WIDTH + j;
      magic_square[i][j] = n + 1;
    }
  }

  // Find first number that can be swapped to form a magic square
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      n = i * WIDTH + j;
      if (magic_square[i][j] != n + 1) {
        temp = magic_square[i][j];
        magic_square[i][j] = magic_square[i][WIDTH - 1 - j];
        magic_square[i][WIDTH - 1 - j] = temp;
        break;
      }
    }
    if (j < WIDTH) continue;
    break;
  }

  // Print border
  printf("%s\n", title);
  for (i = 0; i <= HEIGHT; i++) {
    for (j = 0; j <= WIDTH; j++) {
      if (i == 0 || i == HEIGHT || j == 0 || j == WIDTH) {
        printf("%2d", i + j * (HEIGHT + 1) / WIDTH);
      } else {
        printf(" %2d", "   ");
      }
    }
    printf("|\n");
  }

  // Print magic square
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      printf(" %2d", magic_square[i][j]);
    }
    printf("|\n");
  }

  // Print border
  for (i = 0; i <= HEIGHT; i++) {
    for (j = 0; j <= WIDTH; j++) {
      if (i == 0 || i == HEIGHT || j == 0 || j == WIDTH) {
        printf("%2d", i + j * (HEIGHT + 1) / WIDTH);
      } else {
        printf("---");
      }
    }
    printf("|\n");
  }

  // Calculate and print magic constant
  int sum = 0;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      sum += magic_square[i][j];
    }
  }
  printf("\nSUM: %d\n", sum);
  printf("MAGIC CONSTANT: %d\n", (WIDTH * WIDTH + 1) * HEIGHT / 2);

  usleep(OFFSET * 1000); // Linus Torvalds sleep style

  return 0;
}