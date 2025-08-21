//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int maze[ROWS][COLS];
int visited[ROWS][COLS];
int distances[ROWS][COLS];

int startRow, startCol, endRow, endCol;

bool is_valid_move(int row, int col)
{
  return (row >= 0 && row < ROWS && col >= 0 && col < COLS && !visited[row][col] && maze[row][col] != 1);
}

int get_distance(int row, int col)
{
  return distances[row][col];
}

void set_distance(int row, int col, int distance)
{
  distances[row][col] = distance;
}

void print_maze()
{
  for (int i = 0; i < ROWS; i++)
  {
    for (int j = 0; j < COLS; j++)
    {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

void print_visited()
{
  for (int i = 0; i < ROWS; i++)
  {
    for (int j = 0; j < COLS; j++)
    {
      printf("%d ", visited[i][j]);
    }
    printf("\n");
  }
}

void print_distances()
{
  for (int i = 0; i < ROWS; i++)
  {
    for (int j = 0; j < COLS; j++)
    {
      printf("%d ", distances[i][j]);
    }
    printf("\n");
  }
}

bool find_path()
{
  int queue[ROWS * COLS][2];
  int head = 0, tail = 0;

  queue[tail][0] = startRow;
  queue[tail][1] = startCol;
  tail++;

  while (head < tail)
  {
    int row = queue[head][0];
    int col = queue[head][1];
    head++;

    if (row == endRow && col == endCol)
    {
      return true;
    }

    if (is_valid_move(row - 1, col))
    {
      queue[tail][0] = row - 1;
      queue[tail][1] = col;
      tail++;

      visited[row - 1][col] = true;
      set_distance(row - 1, col, get_distance(row, col) + 1);
    }

    if (is_valid_move(row + 1, col))
    {
      queue[tail][0] = row + 1;
      queue[tail][1] = col;
      tail++;

      visited[row + 1][col] = true;
      set_distance(row + 1, col, get_distance(row, col) + 1);
    }

    if (is_valid_move(row, col - 1))
    {
      queue[tail][0] = row;
      queue[tail][1] = col - 1;
      tail++;

      visited[row][col - 1] = true;
      set_distance(row, col - 1, get_distance(row, col) + 1);
    }

    if (is_valid_move(row, col + 1))
    {
      queue[tail][0] = row;
      queue[tail][1] = col + 1;
      tail++;

      visited[row][col + 1] = true;
      set_distance(row, col + 1, get_distance(row, col) + 1);
    }
  }

  return false;
}

int main()
{
  srand(time(NULL));

  // Initialize maze
  for (int i = 0; i < ROWS; i++)
  {
    for (int j = 0; j < COLS; j++)
    {
      maze[i][j] = rand() % 2;
    }
  }

  // Set start and end points
  startRow = 0;
  startCol = 0;
  endRow = ROWS - 1;
  endCol = COLS - 1;

  // Initialize visited array
  for (int i = 0; i < ROWS; i++)
  {
    for (int j = 0; j < COLS; j++)
    {
      visited[i][j] = false;
      distances[i][j] = -1;
    }
  }

  // Find path
  bool path_found = find_path();

  // Print results
  printf("Maze:\n");
  print_maze();
  printf("\nVisited:\n");
  print_visited();
  printf("\nDistances:\n");
  print_distances();

  if (path_found)
  {
    printf("\nPath found from (%d, %d) to (%d, %d)\n", startRow, startCol, endRow, endCol);
  }
  else
  {
    printf("\nNo path found\n");
  }

  return 0;
}