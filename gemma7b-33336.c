//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.1415926535

void qr_code_generate(char *data)
{
  int i, j, k, l, n, m, h, w;
  char **matrix;

  n = strlen(data) + 1;
  m = n * 3;
  h = (int)ceil(m / 2);
  w = (int)ceil(h * 2);

  matrix = (char **)malloc(h * sizeof(char *) + 1);
  for (i = 0; i < h; i++)
  {
    matrix[i] = (char *)malloc(w * sizeof(char) + 1);
  }

  for (i = 0; i < h; i++)
  {
    for (j = 0; j < w; j++)
    {
      matrix[i][j] = 0;
    }
  }

  k = 0;
  for (i = 0; i < n; i++)
  {
    for (j = 0; j < 3; j++)
    {
      l = data[k] & 0b11;
      matrix[i][j] = l;
      k++;
    }
  }

  for (i = 0; i < h; i++)
  {
    for (j = 0; j < w; j++)
    {
      printf("%c ", matrix[i][j]);
    }
    printf("\n");
  }

  for (i = 0; i < h; i++)
  {
    free(matrix[i]);
  }
  free(matrix);
}

int main()
{
  char data[] = "Hello, world!";
  qr_code_generate(data);

  return 0;
}