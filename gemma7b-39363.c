//Gemma-7B DATASET v1.0 Category: Pathfinding algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int x, y, i, j, a[MAX][MAX], distance[MAX][MAX], parent[MAX][MAX];

    // Initialize the grid
    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            a[i][j] = 0;
            distance[i][j] = MAX;
            parent[i][j] = -1;
        }
    }

    // Create the grid
    a[0][0] = 10;
    a[0][1] = 5;
    a[1][0] = 15;
    a[1][1] = 8;
    a[2][0] = 20;
    a[2][1] = 12;

    // Find the shortest path
    distance[0][0] = 0;
    parent[0][0] = -1;

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (distance[i][j] == MAX)
            {
                continue;
            }

            // Calculate the new distance and parent
            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    if (i + di >= 0 && i + di < MAX && j + dj >= 0 && j + dj < MAX && a[i + di][j + dj] != 0)
                    {
                        int newDistance = distance[i][j] + a[i + di][j + dj];
                        if (newDistance < distance[i + di][j + dj])
                        {
                            distance[i + di][j + dj] = newDistance;
                            parent[i + di][j + dj] = i * MAX + j;
                        }
                    }
                }
            }
        }
    }

    // Print the shortest path
    printf("The shortest path is:\n");
    i = MAX - 1;
    j = MAX - 1;
    while (parent[i][j] != -1)
    {
        printf("(%d, %d) ", i, j);
        i = parent[i][j] / MAX;
        j = parent[i][j] % MAX;
    }
    printf("(%d, %d)\n", 0, 0);

    return 0;
}