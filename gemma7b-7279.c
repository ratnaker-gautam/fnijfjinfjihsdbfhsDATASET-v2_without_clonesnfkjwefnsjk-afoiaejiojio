//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: active
#include <stdio.h>
#include <stdlib.h>

void main()
{
  int **a = NULL, **b = NULL, **c = NULL;
  int i, j, k;

  // Allocate memory for the matrices
  a = (int **)malloc(5 * sizeof(int *));
  for (i = 0; i < 5; i++)
  {
    a[i] = (int *)malloc(5 * sizeof(int));
  }

  b = (int **)malloc(5 * sizeof(int *));
  for (i = 0; i < 5; i++)
  {
    b[i] = (int *)malloc(5 * sizeof(int));
  }

  c = (int **)malloc(5 * sizeof(int *));
  for (i = 0; i < 5; i++)
  {
    c[i] = (int *)malloc(5 * sizeof(int));
  }

  // Initialize the matrices
  for (i = 0; i < 5; i++)
  {
    for (j = 0; j < 5; j++)
    {
      a[i][j] = 0;
      b[i][j] = 0;
      c[i][j] = 0;
    }
  }

  // Perform matrix multiplication
  for (k = 0; k < 5; k++)
  {
    for (i = 0; i < 5; i++)
    {
      for (j = 0; j < 5; j++)
      {
        c[i][j] = 0;
        for (int l = 0; l < 5; l++)
        {
          c[i][j] += a[i][l] * b[l][j];
        }
      }
    }
  }

  // Print the result
  for (i = 0; i < 5; i++)
  {
    for (j = 0; j < 5; j++)
    {
      printf("%d ", c[i][j]);
    }
    printf("\n");
  }

  // Free the memory
  for (i = 0; i < 5; i++)
  {
    for (j = 0; j < 5; j++)
    {
      free(a[i][j]);
      free(b[i][j]);
      free(c[i][j]);
    }
    free(a[i]);
    free(b[i]);
    free(c[i]);
  }
  free(a);
  free(b);
  free(c);

  return 0;
}