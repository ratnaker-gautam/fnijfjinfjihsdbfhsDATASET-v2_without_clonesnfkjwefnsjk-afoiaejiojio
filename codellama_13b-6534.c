//Code Llama-13B DATASET v1.0 Category: Text to ASCII art generator ; Style: inquisitive
/*
 * A unique C Text to ASCII art generator example program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 50

void print_ascii_art(char *input) {
  int width = strlen(input);
  int height = (int) sqrt(width);
  char **grid = malloc(height * sizeof(char *));
  for (int i = 0; i < height; i++) {
    grid[i] = malloc(width * sizeof(char));
  }
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      grid[i][j] = ' ';
    }
  }
  int index = 0;
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      if (index >= strlen(input)) {
        break;
      }
      grid[i][j] = input[index];
      index++;
    }
  }
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
  for (int i = 0; i < height; i++) {
    free(grid[i]);
  }
  free(grid);
}

int main() {
  char input[] = "Hello, World!";
  print_ascii_art(input);
  return 0;
}