//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 1024
#define HEIGHT 768

unsigned char pixels[WIDTH * HEIGHT * 3];

int main() {
  // Open a file for writing the pixel data
  FILE *file = fopen("surprised.ppm", "wb");
  if (file == NULL) {
    perror("Error opening file");
    return 1;
  }

  // Write the header for the PPM file
  fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

  // Generate the pixel data
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      // Calculate the pixel color
      int r = 255;
      int g = 255;
      int b = 255;

      // Draw the surprised face
      if (x > WIDTH / 4 && x < WIDTH * 3 / 4 && y > HEIGHT / 4 && y < HEIGHT * 3 / 4) {
        r = 0;
        g = 0;
        b = 0;
      } else if (x > WIDTH / 3 && x < WIDTH * 2 / 3 && y > HEIGHT / 3 && y < HEIGHT * 2 / 3) {
        r = 255;
        g = 255;
        b = 0;
      } else if (x > WIDTH / 2 && x < WIDTH * 3 / 2 && y > HEIGHT / 2 && y < HEIGHT * 3 / 2) {
        r = 0;
        g = 255;
        b = 255;
      }

      // Write the pixel data to the file
      pixels[3 * (y * WIDTH + x) + 0] = r;
      pixels[3 * (y * WIDTH + x) + 1] = g;
      pixels[3 * (y * WIDTH + x) + 2] = b;
    }
  }

  // Write the pixel data to the file
  fwrite(pixels, sizeof(pixels), 1, file);

  // Close the file
  fclose(file);

  return 0;
}