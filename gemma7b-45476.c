//Gemma-7B DATASET v1.0 Category: Digital Watermarking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void watermark(char *image, char *message)
{
  int i, j, k, l, w, h, found = 0;
  FILE *fp;

  fp = fopen(image, "r");
  fscanf(fp, "%d %d", &w, &h);
  fclose(fp);

  image = (char *)realloc(image, w * h * 3);

  fp = fopen(image, "w");
  fprintf(fp, "%d %d", w, h);
  fclose(fp);

  l = strlen(message);
  for (i = 0; i < w * h; i++)
  {
    for (j = 0; j < l; j++)
    {
      k = i + j;
      if (k >= 0 && k < w * h && image[k] == 0)
      {
        image[k] = message[j];
        found = 1;
      }
    }
  }

  if (found)
  {
    printf("Watermarking successful!\n");
  }
  else
  {
    printf("Watermarking failed.\n");
  }
}

int main()
{
  char *image = "love.jpg";
  char *message = "I love you, forever.";

  watermark(image, message);

  return 0;
}