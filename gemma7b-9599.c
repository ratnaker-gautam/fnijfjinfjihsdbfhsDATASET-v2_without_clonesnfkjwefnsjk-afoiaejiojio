//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: retro
#include <stdio.h>
#include <string.h>

void image_to_ascii(char image[], int width, int height)
{
  for (int y = 0; y < height; y++)
  {
    for (int x = 0; x < width; x++)
    {
      int pixel_value = image[x + y * width];
      switch (pixel_value)
      {
        case 0:
          printf(" ");
          break;
        case 1:
          printf(". ");
          break;
        case 2:
          printf(".. ");
          break;
        case 3:
          printf("... ");
          break;
        case 4:
          printf(".... ");
          break;
        case 5:
          printf("..... ");
          break;
        case 6:
          printf("...... ");
          break;
        case 7:
          printf("------- ");
          break;
      }
    }
    printf("\n");
  }
}

int main()
{
  char image[] = {
    0, 1, 1, 0, 0,
    1, 1, 1, 1, 0,
    1, 1, 1, 1, 1,
    0, 0, 0, 0, 0
  };
  int width = 5;
  int height = 4;

  image_to_ascii(image, width, height);

  return 0;
}