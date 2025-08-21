//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

int main() {
  int width = 800;
  int height = 600;
  int scale = 4;

  // Create a bitmap header
  unsigned char header[14] = {
    0x42, 0x4D, 0x36, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x36, 0x00, 0x00, 0x00
  };
  // Set the image width and height
  header[18] = width >> 8;
  header[19] = width & 0xFF;
  header[22] = height >> 8;
  header[23] = height & 0xFF;
  // Set the number of planes to 1
  header[26] = 1;
  // Set the number of bits per pixel to 24
  header[28] = 24;
  // Open a file for writing
  FILE *file = fopen("medieval.bmp", "wb");
  // Write the header to the file
  fwrite(header, sizeof(header), 1, file);

  // Create an array of pixels
  unsigned char pixels[width * height * 3];

  // Set the background color to white
  for (int i = 0; i < width * height * 3; i++) {
    pixels[i] = 255;
  }

  // Draw a black rectangle
  for (int x = 100 * scale; x < 200 * scale; x++) {
    for (int y = 100 * scale; y < 200 * scale; y++) {
      pixels[(y * width + x) * 3] = 0;
      pixels[(y * width + x) * 3 + 1] = 0;
      pixels[(y * width + x) * 3 + 2] = 0;
    }
  }

  // Draw a red circle
  for (int x = 300 * scale; x < 400 * scale; x++) {
    for (int y = 300 * scale; y < 400 * scale; y++) {
      if ((x - 350 * scale) * (x - 350 * scale) + (y - 350 * scale) * (y - 350 * scale) < 50 * scale * 50 * scale) {
        pixels[(y * width + x) * 3] = 255;
        pixels[(y * width + x) * 3 + 1] = 0;
        pixels[(y * width + x) * 3 + 2] = 0;
      }
    }
  }

  // Draw a green triangle
  for (int x = 500 * scale; x < 600 * scale; x++) {
    for (int y = 500 * scale; y < 600 * scale; y++) {
      if (x - 550 * scale + y - 550 * scale > 0 && x - 550 * scale - y + 650 * scale > 0 && y - 550 * scale < 100 * scale) {
        pixels[(y * width + x) * 3] = 0;
        pixels[(y * width + x) * 3 + 1] = 255;
        pixels[(y * width + x) * 3 + 2] = 0;
      }
    }
  }

  // Draw a blue line
  for (int x = 700 * scale; x < 800 * scale; x++) {
    for (int y = 600 * scale / 2; y < 600 * scale / 2 + 10 * scale; y++) {
      pixels[(y * width + x) * 3] = 0;
      pixels[(y * width + x) * 3 + 1] = 0;
      pixels[(y * width + x) * 3 + 2] = 255;
    }
  }

  // Write the pixels to the file
  fwrite(pixels, sizeof(pixels), 1, file);
  // Close the file
  fclose(file);

  return 0;
}