//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

char canvas[HEIGHT][WIDTH];

void draw(int x, int y, char c) {
  if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
    canvas[y][x] = c;
  }
}

void line(int x1, int y1, int x2, int y2, char c) {
  int dx = x2 - x1;
  int dy = y2 - y1;
  float slope = (float)dy / (float)dx;
  for (int i = 0; i <= abs(dx); i++) {
    int x = x1 + i * (dx / abs(dx));
    int y = y1 + i * slope;
    draw(x, y, c);
  }
}

void circle(int x, int y, int radius, char c) {
  for (int i = -radius; i <= radius; i++) {
    for (int j = -radius; j <= radius; j++) {
      if (i * i + j * j <= radius * radius) {
        draw(x + i, y + j, c);
      }
    }
  }
}

void fill(int x, int y, char c) {
  if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && canvas[y][x] != c) {
    canvas[y][x] = c;
    fill(x - 1, y, c);
    fill(x + 1, y, c);
    fill(x, y - 1, c);
    fill(x, y + 1, c);
  }
}

void save(const char *filename) {
  FILE *fp = fopen(filename, "w");
  fprintf(fp, "P2\n%d %d\n255\n", WIDTH, HEIGHT);
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      fprintf(fp, "%d ", canvas[i][j]);
    }
    fprintf(fp, "\n");
  }
  fclose(fp);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  memset(canvas, ' ', sizeof(canvas));

  line(0, 0, WIDTH - 1, HEIGHT - 1, '#');
  line(WIDTH - 1, 0, 0, HEIGHT - 1, '#');
  circle(WIDTH / 2, HEIGHT / 2, 10, '$');
  fill(WIDTH / 2, HEIGHT / 2, '%');

  save(argv[1]);

  return 0;
}