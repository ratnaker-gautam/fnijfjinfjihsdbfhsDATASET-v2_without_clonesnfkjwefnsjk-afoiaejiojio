//Gemma-7B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define IMAGE_WIDTH 256
#define IMAGE_HEIGHT 256

unsigned char image[IMAGE_WIDTH * IMAGE_HEIGHT];

void flipImage(void)
{
  int i, j;
  for (i = 0; i < IMAGE_HEIGHT; i++)
  {
    for (j = 0; j < IMAGE_WIDTH; j++)
    {
      image[i * IMAGE_WIDTH + j] = image[IMAGE_HEIGHT - 1 - i * IMAGE_WIDTH - j];
    }
  }
}

void changeBrightness(int brightness)
{
  int i, j;
  for (i = 0; i < IMAGE_HEIGHT; i++)
  {
    for (j = 0; j < IMAGE_WIDTH; j++)
    {
      image[i * IMAGE_WIDTH + j] += brightness;
    }
  }
}

void changeContrast(int contrast)
{
  int i, j;
  for (i = 0; i < IMAGE_HEIGHT; i++)
  {
    for (j = 0; j < IMAGE_WIDTH; j++)
    {
      image[i * IMAGE_WIDTH + j] = (image[i * IMAGE_WIDTH + j] - 128) * contrast + 128;
    }
  }
}

int main(void)
{
  flipImage();
  changeBrightness(50);
  changeContrast(1.5);

  return 0;
}