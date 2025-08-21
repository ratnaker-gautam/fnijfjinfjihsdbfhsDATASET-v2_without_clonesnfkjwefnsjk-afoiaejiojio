//Code Llama-13B DATASET v1.0 Category: Pixel Art Generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define NUM_COLORS 8

typedef struct {
  char symbol;
  int color;
} Pixel;

void generate_pixel_art(Pixel pixels[HEIGHT][WIDTH]) {
  srand(time(NULL));
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      pixels[i][j].symbol = (char)(rand() % 26 + 'a');
      pixels[i][j].color = rand() % NUM_COLORS;
    }
  }
}

void display_pixel_art(Pixel pixels[HEIGHT][WIDTH]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", pixels[i][j].symbol);
    }
    printf("\n");
  }
}

void save_pixel_art(Pixel pixels[HEIGHT][WIDTH], char *filename) {
  FILE *fp = fopen(filename, "w");
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      fprintf(fp, "%c", pixels[i][j].symbol);
    }
    fprintf(fp, "\n");
  }
  fclose(fp);
}

void main() {
  Pixel pixels[HEIGHT][WIDTH];
  generate_pixel_art(pixels);
  display_pixel_art(pixels);
  save_pixel_art(pixels, "pixel_art.txt");
}