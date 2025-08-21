//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void image_to_ascii(char *image_file)
{
  FILE *fp = fopen(image_file, "r");
  if (fp == NULL)
  {
    perror("Error opening file");
    exit(1);
  }

  char image_data[1000];
  fread(image_data, 1, 1000, fp);
  fclose(fp);

  int width = 10;
  int height = 10;
  int pixels[height][width];

  for (int y = 0; y < height; y++)
  {
    for (int x = 0; x < width; x++)
    {
      pixels[y][x] = (image_data[y * width + x] & 0xFF) / 2;
    }
  }

  for (int y = 0; y < height; y++)
  {
    for (int x = 0; x < width; x++)
    {
      switch (pixels[y][x])
      {
        case 0:
          printf(" ");
          break;
        case 1:
          printf(".");
          break;
        case 2:
          printf("=");
          break;
        case 3:
          printf("$");
          break;
        case 4:
          printf("#");
          break;
        case 5:
          printf("%");
          break;
        default:
          printf("!");
          break;
      }
    }
    printf("\n");
  }
}

int main()
{
  image_to_ascii("image.jpg");

  return 0;
}