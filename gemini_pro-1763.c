//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: statistical
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480

unsigned char pixels[WIDTH][HEIGHT][3];

void generate_pixel_art(unsigned char pixels[][HEIGHT][3]) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      double x = (double)i / WIDTH;
      double y = (double)j / HEIGHT;

      double r = 0.0;
      double g = 0.0;
      double b = 0.0;

      // Generate a random number between 0 and 1.
      double rand_num = (double)rand() / (double)RAND_MAX;

      // Use the random number to generate a color.
      if (rand_num < 0.33) {
        r = 1.0;
        g = 0.0;
        b = 0.0;
      } else if (rand_num < 0.66) {
        r = 0.0;
        g = 1.0;
        b = 0.0;
      } else {
        r = 0.0;
        g = 0.0;
        b = 1.0;
      }

      // Set the pixel color.
      pixels[i][j][0] = (unsigned char)(r * 255.0);
      pixels[i][j][1] = (unsigned char)(g * 255.0);
      pixels[i][j][2] = (unsigned char)(b * 255.0);
    }
  }
}

int main() {
  // Generate the pixel art.
  generate_pixel_art(pixels);

  // Write the pixel art to a file.
  FILE *fp = fopen("pixel_art.ppm", "wb");
  fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
  fwrite(pixels, sizeof(unsigned char), WIDTH * HEIGHT * 3, fp);
  fclose(fp);

  return 0;
}