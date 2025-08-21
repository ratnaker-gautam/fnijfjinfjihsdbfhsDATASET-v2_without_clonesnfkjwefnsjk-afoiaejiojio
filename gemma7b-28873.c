//Gemma-7B DATASET v1.0 Category: Pathfinding algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int graph[MAX][MAX] = {{0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
                              {1, 0, 1, 1, 0, 0, 0, 0, 0, 0},
                              {1, 1, 0, 1, 1, 0, 0, 0, 0, 0},
                              {0, 1, 1, 0, 1, 1, 0, 0, 0, 0},
                              {0, 0, 1, 1, 0, 1, 0, 0, 0, 0},
                              {0, 0, 0, 1, 1, 0, 1, 0, 0, 0},
                              {0, 0, 0, 0, 0, 1, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 1, 0, 1, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 1},
                              {0, 0, 0, 0, 0, 0, 0, 0, 1, 0}
                           };

    int x = 2, y = 2, start_x = 1, start_y = 1, end_x = 3, end_y = 3;

    findPath(graph, x, y, start_x, start_y, end_x, end_y);

    return 0;
}

void findPath(int graph[MAX][MAX], int x, int y, int start_x, int start_y, int end_x, int end_y)
{
    int dx[] = {0, 0, 1, -1, 0, 0};
    int dy[] = {0, 1, 0, 0, 1, -1};
    int i, j, visited[MAX][MAX] = {{0, 0}};

    visited[start_x][start_y] = 1;

    for (i = 0; i < 6; i++)
    {
        int next_x = start_x + dx[i];
        int next_y = start_y + dy[i];

        if (next_x >= 0 && next_x < MAX && next_y >= 0 && next_y < MAX && graph[next_x][next_y] && !visited[next_x][next_y])
        {
            visited[next_x][next_y] = 1;
            start_x = next_x;
            start_y = next_y;
        }
    }

    if (start_x == end_x && start_y == end_y)
    {
        printf("Path found!");
    }
    else
    {
        printf("No path found!");
    }
}