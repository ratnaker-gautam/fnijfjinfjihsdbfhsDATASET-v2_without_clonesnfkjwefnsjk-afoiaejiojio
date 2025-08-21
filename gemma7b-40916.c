//Gemma-7B DATASET v1.0 Category: Pixel Art Generator ; Style: happy
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 16
#define HEIGHT 16

unsigned char pixels[WIDTH * HEIGHT];

void draw_pixel(int x, int y, unsigned char color)
{
  pixels[x + WIDTH * y] = color;
}

void draw_line(int x1, int y1, int x2, int y2, unsigned char color)
{
  int dx = x2 - x1;
  int dy = y2 - y1;
  int steps = abs(dx) + abs(dy);
  for (int i = 0; i < steps; i++)
  {
    int x = x1 + i * dx / steps;
    int y = y1 + i * dy / steps;
    draw_pixel(x, y, color);
  }
}

void draw_circle(int x, int y, int radius, unsigned char color)
{
  int i;
  for (i = 0; i < radius; i++)
  {
    int dx = x - i;
    int dy = y - i;
    if (dx * dx + dy * dy <= radius * radius)
    {
      draw_pixel(dx, dy, color);
    }
  }
}

int main()
{
  srand(time(NULL));
  for (int i = 0; i < WIDTH * HEIGHT; i++)
  {
    pixels[i] = 0;
  }

  draw_pixel(5, 5, 255);
  draw_line(0, 0, 15, 15, 255);
  draw_circle(8, 8, 3, 255);

  for (int i = 0; i < WIDTH * HEIGHT; i++)
  {
    printf("%u ", pixels[i]);
  }

  printf("\n");

  return 0;
}