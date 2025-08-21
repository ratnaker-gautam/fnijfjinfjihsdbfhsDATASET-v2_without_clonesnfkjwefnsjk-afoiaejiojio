//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int main() {
  srand(time(NULL));
  int width = 800;
  int height = 600;
  int max_iterations = 1000;
  int zoom = 1;
  int x0 = width / 2;
  int y0 = height / 2;
  double xmin = -2.0;
  double xmax = 1.0;
  double ymin = -1.5;
  double ymax = 1.5;
  int i, j, k;
  int iterations;
  double x, y;
  double real, imag;
  FILE *fp;
  char filename[100];

  for (int n = 0; n < 20; n++) {
    zoom /= 2;
    max_iterations *= 2;
    sprintf(filename, "fractal_%d.bmp", n);
    fp = fopen(filename, "wb");
    if (fp == NULL) {
      printf("Error: Cannot create file %s\n", filename);
      return 1;
    }
    fprintf(fp, "BM");
    fwrite(&width, 4, 1, fp);
    fwrite(&height, 4, 1, fp);
    fwrite(&width, 4, 1, fp);
    fwrite(&height, 4, 1, fp);
    fwrite(&max_iterations, 1, 1, fp);

    for (i = 0; i < width; i++) {
      for (j = 0; j < height; j++) {
        x = xmin + i * (xmax - xmin) / width;
        y = ymin + j * (ymax - ymin) / height;
        real = imag = 0.0;
        for (k = 0; k < max_iterations; k++) {
          real = x * x - y * y + 0.1 * y;
          y = 2.0 * x * y + 1.5;
          if (real * real + y * y > 4.0) {
            break;
          }
        }
        iterations = k;
        if (iterations == max_iterations) {
          fprintf(fp, "\xFF\xFF\xFF");
        } else {
          fprintf(fp, "\x00\x00\x00");
        }
      }
    }
    fclose(fp);
  }

  return 0;
}