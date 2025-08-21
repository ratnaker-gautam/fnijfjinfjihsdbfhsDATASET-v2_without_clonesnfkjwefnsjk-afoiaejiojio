//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 1
#define MAX_COLORS 256

typedef struct {
  int r;
  int g;
  int b;
} Color;

Color palette[MAX_COLORS];
int num_colors;

void init_palette() {
  srand(time(NULL));
  for (int i = 0; i < MAX_COLORS; i++) {
    palette[i].r = rand() % 256;
    palette[i].g = rand() % 256;
    palette[i].b = rand() % 256;
  }
  num_colors = MAX_COLORS;
}

void generate_pixel_art(char* filename) {
  FILE* fp = fopen(filename, "w");
  if (fp == NULL) {
    printf("Error: Could not open file %s\n", filename);
    exit(1);
  }

  fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

  int index = 0;
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      Color color = palette[index % num_colors];
      fprintf(fp, "%d %d %d ", color.r, color.g, color.b);
      index++;
    }
  }

  fclose(fp);
}

int main() {
  init_palette();
  generate_pixel_art("pixel_art.png");
  return 0;
}