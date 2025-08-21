//Gemma-7B DATASET v1.0 Category: Table Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

int main()
{
  int w, h, n, i, j, k, l, p, q, r, s, t, x, y, z;

  w = rand() % 10 + 1;
  h = rand() % 10 + 1;

  n = w * h;
  i = rand() % n;

  k = 0;
  l = 0;
  p = 0;
  q = 0;
  r = 0;
  s = 0;
  t = 0;
  x = 0;
  y = 0;
  z = 0;

  for (i = 0; i < n; i++)
  {
    for (j = 0; j < n; j++)
    {
      if (i == i && j == j)
      {
        printf("%c ", 'A' + k);
      }
      else
      {
        printf("%c ", 'A' + l);
      }
    }
    printf("\n");
  }

  for (i = 0; i < w; i++)
  {
    for (j = 0; j < h; j++)
    {
      printf("%c ", 'A' + p);
    }
    printf("\n");
  }

  return 0;
}