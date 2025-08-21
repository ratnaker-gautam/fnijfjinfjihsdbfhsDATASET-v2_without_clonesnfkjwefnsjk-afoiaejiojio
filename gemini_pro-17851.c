//GEMINI-pro DATASET v1.0 Category: Educational ; Style: artistic
//  _ __   ______  ____        _____  ___    ____
 // | '_ \ |  ____|/ __ \      / ____||__ \  / __ \  
//  | | | || |__   |  |  | ___| |       ) | | |  | | 
//  | |_| ||  __|  |  |  |/ _ \ |____ / /  | |  | | 
//   \___/ | |____  |__|  |\___/\_____/  |  |  |__|  
//         |______|_________|

#include <stdio.h>
#include <stdlib.h>

// Define the canvas size
#define WIDTH 80
#define HEIGHT 25

// Define the colors
#define BLACK 0
#define WHITE 1
#define RED   2
#define GREEN 3
#define BLUE  4

// Create the canvas
int canvas[HEIGHT][WIDTH];

// The main function as the artist
int main() {
  // Clear the canvas
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      canvas[y][x] = WHITE;
    }
  }

  // Draw the easel
  for (int y = 5; y < HEIGHT; y++) {
    canvas[y][WIDTH / 2] = BLACK;
  }

  // Draw the painting
  for (int y = 10; y < 15; y++) {
    for (int x = 10; x < WIDTH - 10; x++) {
      canvas[y][x] = BLUE;
    }
  }

  // Display the canvas
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      switch (canvas[y][x]) {
        case BLACK:
          printf("██");
          break;
        case WHITE:
          printf("  ");
          break;
        case RED:
          printf("██");
          break;
        case GREEN:
          printf("██");
          break;
        case BLUE:
          printf("██");
          break;
      }
    }
    printf("\n");
  }

  return 0;
}