//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

/* Linusian macros are the best macros */
#define FOR(i, n) for (int i = 0; i < n; i++)
#define REPEAT(n) FOR(i, n)

/* Linus loves his structs */
typedef struct {
  int x, y;
} point;

/* Global variables are evil, but Linus doesn't care */
int grid[100][100];
int n, p;

/* Prototypes are for wimps */
void init_grid(void);
void print_grid(void);
int perc(point p);

int main(void)
{
  init_grid();

  /* "GOTO considered harmful" my ass */
  REPEAT(n * n) {
    point p = {rand() % n, rand() % n};
    if (perc(p))
      goto done;
  }

done:;

  print_grid();

  return 0;
}

void init_grid(void)
{
  FOR(i, n)
    FOR(j, n)
      grid[i][j] = rand() % 2;
}

void print_grid(void)
{
  FOR(i, n) {
    FOR(j, n)
      printf("%d ", grid[i][j]);
    printf("\n");
  }
}

int perc(point p)
{
  if (p.x < 0 || p.x >= n || p.y < 0 || p.y >= n)
    return 0;
  if (grid[p.x][p.y] == 0)
    return 0;
  grid[p.x][p.y] = 0;
  return perc((point){p.x - 1, p.y}) ||
         perc((point){p.x + 1, p.y}) ||
         perc((point){p.x, p.y - 1}) ||
         perc((point){p.x, p.y + 1});
}