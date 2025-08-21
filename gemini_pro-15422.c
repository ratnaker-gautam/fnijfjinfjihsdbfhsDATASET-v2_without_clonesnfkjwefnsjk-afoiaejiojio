//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define PROBABILITY 0.5

// Grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void initialize_grid()
{
  for (int i = 0; i < GRID_SIZE; i++)
  {
    for (int j = 0; j < GRID_SIZE; j++)
    {
      // Generate a random number between 0 and 1
      double r = (double)rand() / (double)RAND_MAX;

      // If the random number is less than the probability, set the cell to open
      if (r < PROBABILITY)
      {
        grid[i][j] = 1;
      }
      // Otherwise, set the cell to closed
      else
      {
        grid[i][j] = 0;
      }
    }
  }
}

// Function to print the grid
void print_grid()
{
  for (int i = 0; i < GRID_SIZE; i++)
  {
    for (int j = 0; j < GRID_SIZE; j++)
    {
      // Print the cell value
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a cell is open
int is_open(int i, int j)
{
  // Check if the cell is within the grid
  if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE)
  {
    return 0;
  }

  // Check if the cell is open
  return grid[i][j];
}

// Function to check if a cell is part of a cluster
int is_cluster(int i, int j)
{
  // Check if the cell is open
  if (!is_open(i, j))
  {
    return 0;
  }

  // Check if the cell is already part of a cluster
  if (grid[i][j] == 2)
  {
    return 1;
  }

  // Mark the cell as part of a cluster
  grid[i][j] = 2;

  // Check if the cell is connected to any other open cells
  if (is_cluster(i - 1, j) || is_cluster(i + 1, j) || is_cluster(i, j - 1) || is_cluster(i, j + 1))
  {
    return 1;
  }

  // Otherwise, the cell is not part of a cluster
  return 0;
}

// Function to find the size of the largest cluster
int find_largest_cluster()
{
  int max_size = 0;

  for (int i = 0; i < GRID_SIZE; i++)
  {
    for (int j = 0; j < GRID_SIZE; j++)
    {
      // Check if the cell is part of a cluster
      if (is_cluster(i, j))
      {
        // Count the number of cells in the cluster
        int count = 1;
        for (int k = 0; k < GRID_SIZE; k++)
        {
          for (int l = 0; l < GRID_SIZE; l++)
          {
            if (grid[k][l] == 2)
            {
              count++;
            }
          }
        }

        // Update the maximum size if necessary
        if (count > max_size)
        {
          max_size = count;
        }
      }
    }
  }

  return max_size;
}

// Main function
int main()
{
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the grid
  initialize_grid();

  // Print the grid
  print_grid();

  // Find the size of the largest cluster
  int max_size = find_largest_cluster();

  // Print the size of the largest cluster
  printf("The size of the largest cluster is: %d\n", max_size);

  return 0;
}