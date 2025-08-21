//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
  // Create a 2D array to store the pixel data
  int pixelData[WIDTH][HEIGHT];

  // Initialize the pixel data to white
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      pixelData[i][j] = 0xFFFFFFFF;
    }
  }

  // Draw a black circle in the center of the image
  int radius = 25;
  int centerX = WIDTH / 2;
  int centerY = HEIGHT / 2;
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (((i - centerX) * (i - centerX) + (j - centerY) * (j - centerY)) <= radius * radius) {
        pixelData[i][j] = 0x00000000;
      }
    }
  }

  // Draw a red rectangle on the left side of the image
  int rectWidth = 20;
  int rectHeight = 50;
  int rectX = 10;
  int rectY = 10;
  for (int i = rectX; i < rectX + rectWidth; i++) {
    for (int j = rectY; j < rectY + rectHeight; j++) {
      pixelData[i][j] = 0xFFFF0000;
    }
  }

  // Draw a green line from the top left corner to the bottom right corner
  int lineX1 = 0;
  int lineY1 = 0;
  int lineX2 = WIDTH - 1;
  int lineY2 = HEIGHT - 1;
  for (float t = 0; t <= 1; t += 0.01) {
    int x = lineX1 + (lineX2 - lineX1) * t;
    int y = lineY1 + (lineY2 - lineY1) * t;
    pixelData[x][y] = 0x00FF0000;
  }

  // Draw a blue triangle in the bottom right corner of the image
  int triangleX1 = WIDTH - 20;
  int triangleY1 = HEIGHT - 20;
  int triangleX2 = WIDTH - 1;
  int triangleY2 = HEIGHT - 1;
  int triangleX3 = WIDTH - 1;
  int triangleY3 = HEIGHT - 40;
  for (int i = triangleX1; i <= triangleX2; i++) {
    for (int j = triangleY1; j <= triangleY2; j++) {
      if (((i - triangleX1) * (triangleY2 - triangleY1) - (j - triangleY1) * (triangleX2 - triangleX1)) <= 0) {
        pixelData[i][j] = 0x0000FF00;
      }
    }
  }
  for (int i = triangleX2; i <= triangleX3; i++) {
    for (int j = triangleY2; j <= triangleY3; j++) {
      if (((i - triangleX2) * (triangleY3 - triangleY2) - (j - triangleY2) * (triangleX3 - triangleX2)) <= 0) {
        pixelData[i][j] = 0x0000FF00;
      }
    }
  }

  // Write the pixel data to a PPM file
  FILE *file = fopen("pixelArt.ppm", "wb");
  fprintf(file, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      fputc((pixelData[i][j] >> 16) & 0xFF, file);
      fputc((pixelData[i][j] >> 8) & 0xFF, file);
      fputc(pixelData[i][j] & 0xFF, file);
    }
  }
  fclose(file);

  return 0;
}