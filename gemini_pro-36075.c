//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 30
#define P 0.6

int grid[N][N];
int cluster[N][N];
int visited[N][N];
int csize[N*N];
int curr_cluster = 0;
int n_clusters = 0;

void print_grid()
{
    printf("  ");
    for (int i = 0; i < N; i++)
        printf("%2d", i % 10);
    printf("\n");

    for (int i = 0; i < N; i++)
    {
        printf("%2d", i % 10);
        for (int j = 0; j < N; j++)
            printf(" %2d", grid[i][j]);
        printf("\n");
    }
}

void print_clusters()
{
    printf("  ");
    for (int i = 0; i < N; i++)
        printf("%2d", i % 10);
    printf("\n");

    for (int i = 0; i < N; i++)
    {
        printf("%2d", i % 10);
        for (int j = 0; j < N; j++)
            printf(" %2d", cluster[i][j]);
        printf("\n");
    }
}

int main()
{
    srand(time(NULL));

    // Generate random grid
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (rand()/(float)RAND_MAX < P)
                grid[i][j] = 1;
            else
                grid[i][j] = 0;
        }
    }

    // Print the grid
    print_grid();

    // Initialize visited array
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            visited[i][j] = 0;

    // Percolate!
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (grid[i][j] == 1 && visited[i][j] == 0)
            {
                // Found a new cluster!
                n_clusters++;
                curr_cluster = n_clusters;
                csize[curr_cluster] = 0;

                // Recursively visit all neighboring cells
                visit(i, j);
            }
        }
    }

    // Print the clusters
    print_clusters();

    return 0;
}

void visit(int x, int y)
{
    // If we've already visited this cell, return
    if (visited[x][y] == 1)
        return;

    // Mark this cell as visited
    visited[x][y] = 1;

    // Add this cell to the current cluster
    cluster[x][y] = curr_cluster;
    csize[curr_cluster]++;

    // Recursively visit all neighboring cells
    if (x > 0 && grid[x-1][y] == 1)
        visit(x-1, y);
    if (x < N-1 && grid[x+1][y] == 1)
        visit(x+1, y);
    if (y > 0 && grid[x][y-1] == 1)
        visit(x, y-1);
    if (y < N-1 && grid[x][y+1] == 1)
        visit(x, y+1);
}