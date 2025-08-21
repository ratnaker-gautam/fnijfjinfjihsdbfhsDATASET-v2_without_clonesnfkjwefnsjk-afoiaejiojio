//Gemma-7B DATASET v1.0 Category: Pixel Art Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 64
#define HEIGHT 32

#define MAX_PIXELS 2048

unsigned int pixels[MAX_PIXELS];

void draw_pixel(int x, int y, int color)
{
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
    return;

  pixels[x + WIDTH * y] = color;
}

void generate_pixel_art(int seed)
{
  srand(seed);

  for (int i = 0; i < MAX_PIXELS; i++)
  {
    pixels[i] = rand() % 256;
  }

  draw_pixel(10, 10, 255);
  draw_pixel(12, 10, 255);
  draw_pixel(14, 10, 255);
  draw_pixel(16, 10, 255);
  draw_pixel(10, 12, 255);
  draw_pixel(12, 12, 255);
  draw_pixel(14, 12, 255);
  draw_pixel(16, 12, 255);
}

int main()
{
  generate_pixel_art(123);

  for (int i = 0; i < MAX_PIXELS; i++)
  {
    printf("%x ", pixels[i]);
  }

  printf("\n");

  return 0;
}