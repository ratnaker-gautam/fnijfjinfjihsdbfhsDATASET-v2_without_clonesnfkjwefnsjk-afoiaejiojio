//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

char *ascii = " .:-+*#%@@";

char map[HEIGHT][WIDTH + 1];

void initMap() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      map[y][x] = ' ';
    }
    map[y][WIDTH] = '\0';
  }
}

void drawLine(int x0, int y0, int x1, int y1) {
  if (x0 == x1) {
    for (int y = y0; y <= y1; y++) {
      map[y][x0] = '#';
    }
  } else if (y0 == y1) {
    for (int x = x0; x <= x1; x++) {
      map[y0][x] = '#';
    }
  }
}

void drawCircle(int x0, int y0, int radius) {
  for (int y = y0 - radius; y <= y0 + radius; y++) {
    for (int x = x0 - radius; x <= x0 + radius; x++) {
      int dx = x - x0;
      int dy = y - y0;
      if (dx * dx + dy * dy <= radius * radius) {
        map[y][x] = '#';
      }
    }
  }
}

void drawText(int x, int y, char *text) {
  int len = strlen(text);
  for (int i = 0; i < len; i++) {
    map[y][x + i] = text[i];
  }
}

void drawRuin() {
  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;
  int width = rand() % 10 + 5;
  int height = rand() % 10 + 5;
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      map[y + j][x + i] = '#';
    }
  }
}

void drawWasteland() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      map[y][x] = ascii[rand() % strlen(ascii)];
    }
  }
}

void printMap() {
  for (int y = 0; y < HEIGHT; y++) {
    printf("%s\n", map[y]);
  }
}

int main() {
  srand(time(NULL));
  initMap();
  drawLine(0, 0, WIDTH - 1, 0);
  drawLine(0, 0, 0, HEIGHT - 1);
  drawLine(WIDTH - 1, 0, WIDTH - 1, HEIGHT - 1);
  drawLine(0, HEIGHT - 1, WIDTH - 1, HEIGHT - 1);
  drawCircle(WIDTH / 2, HEIGHT / 2, 10);
  drawText(10, 10, "Post-Apocalypse");
  drawRuin();
  drawWasteland();
  printMap();
  return 0;
}