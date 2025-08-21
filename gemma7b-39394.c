//Gemma-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int graph[MAX][MAX] = {{0, 1, 1, 0, 1, 0, 0, 0, 0, 0},
{1, 0, 1, 0, 0, 0, 1, 0, 0, 0},
{1, 1, 0, 1, 0, 0, 0, 1, 0, 0},
{0, 0, 1, 0, 1, 0, 0, 0, 0, 0},
{1, 0, 0, 1, 0, 1, 0, 0, 0, 0},
{0, 0, 0, 0, 1, 0, 1, 0, 0, 0},
{0, 1, 0, 0, 0, 1, 0, 0, 0, 0},
{0, 0, 1, 0, 0, 0, 0, 0, 1, 0},
{0, 0, 0, 0, 0, 0, 0, 1, 0, 1},
{0, 0, 0, 0, 0, 0, 0, 0, 1, 0}};

int main()
{
  int i, j, k, color = 1, available[MAX] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

  for (i = 0; i < MAX; i++)
  {
    for (j = 0; j < MAX; j++)
    {
      if (graph[i][j] && available[i] && available[j])
      {
        available[graph[i][j]] = 1;
      }
    }
  }

  for (i = 0; i < MAX; i++)
  {
    for (j = 0; j < MAX; j++)
    {
      if (graph[i][j] && available[i] && available[j])
      {
        graph[i][j] = color++;
      }
    }
  }

  printf("Graph coloring:\n");
  for (i = 0; i < MAX; i++)
  {
    for (j = 0; j < MAX; j++)
    {
      printf("%d ", graph[i][j]);
    }
    printf("\n");
  }

  return 0;
}