//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// Define the Mandelbrot set
#define MANDEL_MAX_ITER 1000

// Define the complex plane boundaries
#define MANDEL_X_MIN -2.0
#define MANDEL_X_MAX 1.0
#define MANDEL_Y_MIN -1.5
#define MANDEL_Y_MAX 1.5

// Define the output image size
#define IMAGE_WIDTH 1024
#define IMAGE_HEIGHT 768

// Define the color palette
#define COLOR_PALETTE_SIZE 256
unsigned int color_palette[COLOR_PALETTE_SIZE];

// Function to generate the Mandelbrot set
int mandelbrot(double cx, double cy) {
  int iter = 0;
  double zx = 0.0, zy = 0.0;
  double temp;

  while (iter < MANDEL_MAX_ITER && zx * zx + zy * zy < 4.0) {
    temp = zx * zx - zy * zy + cx;
    zy = 2.0 * zx * zy + cy;
    zx = temp;
    iter++;
  }

  return iter;
}

// Function to generate the color palette
void generate_color_palette() {
  int i;

  for (i = 0; i < COLOR_PALETTE_SIZE; i++) {
    color_palette[i] = (i << 16) | ((i << 8) & 0x00ff00) | (i & 0x0000ff);
  }
}

// Function to write the image to a file
void write_image(unsigned int *image, int width, int height, char *filename) {
  FILE *fp;
  int i, j;

  fp = fopen(filename, "wb");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  // Write the header
  fprintf(fp, "P6\n%d %d\n255\n", width, height);

  // Write the pixel data
  for (i = 0; i < height; i++) {
    for (j = 0; j < width; j++) {
      fwrite(&image[i * width + j], sizeof(unsigned int), 1, fp);
    }
  }

  fclose(fp);
}

// Main function
int main() {
  unsigned int *image;
  int i, j;
  double dx, dy;

  // Allocate memory for the image
  image = (unsigned int *)malloc(IMAGE_WIDTH * IMAGE_HEIGHT * sizeof(unsigned int));
  if (image == NULL) {
    perror("Error allocating memory");
    exit(1);
  }

  // Generate the color palette
  generate_color_palette();

  // Calculate the pixel size
  dx = (MANDEL_X_MAX - MANDEL_X_MIN) / IMAGE_WIDTH;
  dy = (MANDEL_Y_MAX - MANDEL_Y_MIN) / IMAGE_HEIGHT;

  // Generate the Mandelbrot set
  for (i = 0; i < IMAGE_HEIGHT; i++) {
    for (j = 0; j < IMAGE_WIDTH; j++) {
      double cx = MANDEL_X_MIN + j * dx;
      double cy = MANDEL_Y_MIN + i * dy;
      int iter = mandelbrot(cx, cy);
      image[i * IMAGE_WIDTH + j] = color_palette[iter % COLOR_PALETTE_SIZE];
    }
  }

  // Write the image to a file
  write_image(image, IMAGE_WIDTH, IMAGE_HEIGHT, "mandelbrot.ppm");

  // Free the memory allocated for the image
  free(image);

  return 0;
}