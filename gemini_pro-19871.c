//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = ' ';
    }
  }
}

void draw_text(char *text) {
  int x = 0;
  int y = 0;
  for (int i = 0; i < strlen(text); i++) {
    if (text[i] == '\n') {
      y++;
      x = 0;
    } else {
      grid[y][x] = text[i];
      x++;
    }
  }
}

void draw_border() {
  for (int i = 0; i < HEIGHT; i++) {
    grid[i][0] = '|';
    grid[i][WIDTH - 1] = '|';
  }
  for (int j = 0; j < WIDTH; j++) {
    grid[0][j] = '-';
    grid[HEIGHT - 1][j] = '-';
  }
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  init_grid();
  draw_text("ASCII ART GENERATOR");
  draw_border();
  print_grid();
  return 0;
}