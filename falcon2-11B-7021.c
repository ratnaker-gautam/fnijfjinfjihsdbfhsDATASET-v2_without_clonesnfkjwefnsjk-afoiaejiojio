//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Define the grid size
    int grid_size = 100;

    // Create a 2D array to represent the grid
    int grid[grid_size][grid_size];

    // Initialize the grid with random values
    for (int i = 0; i < grid_size; i++)
    {
        for (int j = 0; j < grid_size; j++)
        {
            grid[i][j] = rand() % 2;
        }
    }

    // Define the boundary conditions
    int left_edge = grid_size - 1;
    int right_edge = 0;
    int top_edge = grid_size - 1;
    int bottom_edge = 0;

    // Define the minimum cluster size
    int min_cluster_size = 4;

    // Initialize the cluster count and max cluster size
    int cluster_count = 0;
    int max_cluster_size = 0;

    // Iterate through the grid to find clusters
    for (int i = 0; i < grid_size; i++)
    {
        for (int j = 0; j < grid_size; j++)
        {
            if (grid[i][j] == 1)
            {
                // Check for connected neighbors
                if (i > left_edge && grid[i - 1][j] == 1)
                {
                    cluster_count++;
                }
                if (j > bottom_edge && grid[i][j - 1] == 1)
                {
                    cluster_count++;
                }
                if (i < right_edge && grid[i + 1][j] == 1)
                {
                    cluster_count++;
                }
                if (j < top_edge && grid[i][j + 1] == 1)
                {
                    cluster_count++;
                }

                // Check if the cluster size is greater than the minimum cluster size
                if (cluster_count >= min_cluster_size)
                {
                    // Check if the cluster size is greater than the max cluster size
                    if (cluster_count > max_cluster_size)
                    {
                        max_cluster_size = cluster_count;
                    }

                    // Mark the cluster as percolated
                    for (int k = 0; k < cluster_count; k++)
                    {
                        grid[i][j] = 2;
                    }

                    // Reset the cluster count
                    cluster_count = 0;
                }
            }
        }
    }

    // Print the final grid
    for (int i = 0; i < grid_size; i++)
    {
        for (int j = 0; j < grid_size; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Print the maximum cluster size
    printf("Max cluster size: %d\n", max_cluster_size);

    return 0;
}