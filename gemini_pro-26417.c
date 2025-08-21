//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define WIDTH 256
#define HEIGHT 192

uint8_t pixels[WIDTH * HEIGHT * 3];

void setPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b)
{
  int index = (x + y * WIDTH) * 3;
  pixels[index] = r;
  pixels[index + 1] = g;
  pixels[index + 2] = b;
}

void writePpmFile(const char *filename)
{
  FILE *file = fopen(filename, "wb");
  if (file == NULL)
  {
    perror("Error opening file");
    return;
  }

  fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
  fwrite(pixels, sizeof(uint8_t), WIDTH * HEIGHT * 3, file);
  fclose(file);
}

int main()
{
  // Define the colors.
  uint8_t black[] = {0, 0, 0};
  uint8_t white[] = {255, 255, 255};
  uint8_t red[] = {255, 0, 0};
  uint8_t green[] = {0, 255, 0};
  uint8_t blue[] = {0, 0, 255};

  // Draw a circle.
  int radius = 50;
  int centerX = WIDTH / 2;
  int centerY = HEIGHT / 2;
  for (int x = -radius; x <= radius; x++)
  {
    for (int y = -radius; y <= radius; y++)
    {
      if (x * x + y * y <= radius * radius)
      {
        setPixel(centerX + x, centerY + y, red[0], red[1], red[2]);
      }
    }
  }

  // Draw a rectangle.
  int width = 100;
  int height = 50;
  int x = 50;
  int y = 50;
  for (int i = 0; i < width; i++)
  {
    for (int j = 0; j < height; j++)
    {
      setPixel(x + i, y + j, green[0], green[1], green[2]);
    }
  }

  // Draw a line.
  int x1 = 100;
  int y1 = 100;
  int x2 = 200;
  int y2 = 150;
  float dx = x2 - x1;
  float dy = y2 - y1;
  float steps = fmax(fabs(dx), fabs(dy));
  for (int i = 0; i < steps; i++)
  {
    float t = i / steps;
    int x = x1 + t * dx;
    int y = y1 + t * dy;
    setPixel(x, y, blue[0], blue[1], blue[2]);
  }

  // Write the PPM file.
  writePpmFile("pixel_art.ppm");

  return 0;
}