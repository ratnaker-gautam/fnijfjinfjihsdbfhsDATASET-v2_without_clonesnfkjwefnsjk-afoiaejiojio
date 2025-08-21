//Gemma-7B DATASET v1.0 Category: Log analysis ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
  int i, j, n, m, k, l, a[100], b[100], c[100], d[100], e[100], f[100], g[100];

  n = 5;
  m = 6;
  k = 7;
  l = 8;

  a[0] = 1;
  b[0] = 2;
  c[0] = 3;
  d[0] = 4;
  e[0] = 5;
  f[0] = 6;
  g[0] = 7;

  for (i = 1; i < n; i++)
  {
    a[i] = a[i - 1] + 1;
  }

  for (j = 1; j < m; j++)
  {
    b[j] = b[j - 1] + 2;
  }

  for (k = 1; k < k; k++)
  {
    c[k] = c[k - 1] + 3;
  }

  for (l = 1; l < l; l++)
  {
    d[l] = d[l - 1] + 4;
  }

  for (i = 0; i < n; i++)
  {
    printf("%d ", a[i]);
  }

  printf("\n");

  for (j = 0; j < m; j++)
  {
    printf("%d ", b[j]);
  }

  printf("\n");

  for (k = 0; k < k; k++)
  {
    printf("%d ", c[k]);
  }

  printf("\n");

  for (l = 0; l < l; l++)
  {
    printf("%d ", d[l]);
  }

  printf("\n");

  return 0;
}