//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Define a palette of colors
  enum colors {
    BLACK = 0,
    RED = 1,
    GREEN = 2,
    BLUE = 4,
    YELLOW = RED | GREEN,
    CYAN = GREEN | BLUE,
    MAGENTA = RED | BLUE,
    WHITE = RED | GREEN | BLUE
  };

  // Create a virtual canvas
  int canvas[10][10] = {0};

  // Draw a rainbow gradient on the canvas
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      canvas[i][j] = i * 8 + j;
    }
  }

  // Print the canvas to the console
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      switch (canvas[i][j]) {
        case BLACK:
          printf("  ");
          break;
        case RED:
          printf("\033[31m##\033[0m");
          break;
        case GREEN:
          printf("\033[32m##\033[0m");
          break;
        case BLUE:
          printf("\033[34m##\033[0m");
          break;
        case YELLOW:
          printf("\033[33m##\033[0m");
          break;
        case CYAN:
          printf("\033[36m##\033[0m");
          break;
        case MAGENTA:
          printf("\033[35m##\033[0m");
          break;
        case WHITE:
          printf("\033[37m##\033[0m");
          break;
      }
    }
    printf("\n");
  }

  return 0;
}