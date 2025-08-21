//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600

int main(int argc, char **argv) {

  // Paranoid initialization
  srand(time(NULL));
  double zoom = 1.0;
  double offset_x = 0.0;
  double offset_y = 0.0;
  int max_iterations = 100;

  // Paranoid input handling
  if (argc > 1) {
    zoom = atof(argv[1]);
  }
  if (argc > 2) {
    offset_x = atof(argv[2]);
  }
  if (argc > 3) {
    offset_y = atof(argv[3]);
  }
  if (argc > 4) {
    max_iterations = atoi(argv[4]);
  }

  // Paranoid memory allocation
  unsigned char *image = malloc(WIDTH * HEIGHT * sizeof(unsigned char));
  if (image == NULL) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }

  // Paranoid computation
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {

      double c_real = (x - WIDTH / 2) * zoom / WIDTH + offset_x;
      double c_imag = (y - HEIGHT / 2) * zoom / HEIGHT + offset_y;

      double z_real = 0.0;
      double z_imag = 0.0;

      int iterations = 0;
      while (iterations < max_iterations && z_real * z_real + z_imag * z_imag < 4.0) {

        double temp = z_real;
        z_real = z_real * z_real - z_imag * z_imag + c_real;
        z_imag = 2 * temp * z_imag + c_imag;

        iterations++;
      }

      image[y * WIDTH + x] = iterations * 255 / max_iterations;
    }
  }

  // Paranoid output
  FILE *fp = fopen("fractal.ppm", "wb");
  if (fp == NULL) {
    perror("fopen");
    exit(EXIT_FAILURE);
  }

  fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
  fwrite(image, WIDTH * HEIGHT * sizeof(unsigned char), 1, fp);
  fclose(fp);

  free(image);

  return EXIT_SUCCESS;
}