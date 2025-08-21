//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int x, y, i, j, a[MAX][MAX], visited[MAX][MAX], path[MAX][MAX], distance[MAX][MAX];

    // Initialize the array
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            a[i][j] = 0;
            visited[i][j] = 0;
            path[i][j] = 0;
            distance[i][j] = 1000;
        }
    }

    // Create the maze
    a[0][0] = 1;
    a[0][2] = 1;
    a[1][0] = 1;
    a[1][2] = 1;
    a[2][0] = 1;
    a[2][2] = 1;

    // Find the shortest path
    distance[0][0] = 0;
    visited[0][0] = 1;
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (visited[i][j] == 0)
            {
                if (distance[i][j] != 1000)
                {
                    int minDistance = 1000;
                    for (int k = -1; k <= 1; k++)
                    {
                        for (int l = -1; l <= 1; l++)
                        {
                            if (a[i + k][j + l] == 0 && distance[i + k][j + l] < minDistance)
                            {
                                minDistance = distance[i + k][j + l];
                                path[i][j] = distance[i + k][j + l] + 1;
                            }
                        }
                    }

                    distance[i][j] = minDistance;
                    visited[i][j] = 1;
                }
            }
        }
    }

    // Print the path
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            printf("%d ", path[i][j]);
        }
        printf("\n");
    }

    return 0;
}