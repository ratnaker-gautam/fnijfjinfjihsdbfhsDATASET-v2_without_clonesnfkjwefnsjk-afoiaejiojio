//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

typedef struct {
  unsigned char r, g, b;
} pixel;

int main() {
  // Initialize the image
  pixel image[WIDTH][HEIGHT];
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      image[i][j].r = (i + j) % 256;
      image[i][j].g = (i - j + 128) % 256;
      image[i][j].b = (i + j - 128) % 256;
    }
  }

  // Flip the image vertically
  for (int i = 0; i < WIDTH / 2; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      pixel temp = image[i][j];
      image[i][j] = image[WIDTH - i - 1][j];
      image[WIDTH - i - 1][j] = temp;
    }
  }

  // Change the brightness and contrast
  float brightness = 0.5;
  float contrast = 1.5;

  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      image[i][j].r = (image[i][j].r + brightness) * contrast;
      image[i][j].g = (image[i][j].g + brightness) * contrast;
      image[i][j].b = (image[i][j].b + brightness) * contrast;
    }
  }

  // Save the image to a file
  FILE *fp = fopen("image.ppm", "w");
  fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      fprintf(fp, "%d %d %d ", image[i][j].r, image[i][j].g, image[i][j].b);
    }
  }

  fclose(fp);

  return 0;
}