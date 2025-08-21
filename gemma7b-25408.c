//Gemma-7B DATASET v1.0 Category: Pathfinding algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int graph[MAX][MAX] = {{0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
                              {1, 0, 1, 1, 0, 0, 0, 0, 0, 0},
                              {1, 1, 0, 1, 1, 0, 0, 0, 0, 0},
                              {0, 1, 1, 0, 1, 1, 0, 0, 0, 0},
                              {0, 0, 1, 1, 0, 1, 1, 0, 0, 0},
                              {0, 0, 0, 1, 1, 0, 1, 1, 0, 0},
                              {0, 0, 0, 0, 0, 1, 1, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 1, 1, 1, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int x_start = 0;
    int y_start = 0;
    int x_goal = 2;
    int y_goal = 2;

    // DFS Algorithm
    int dfs(int x, int y)
    {
        if (x < 0 || x >= MAX || y < 0 || y >= MAX)
            return 0;

        if (graph[x][y] == 0)
            return 0;

        if (x == x_goal && y == y_goal)
            return 1;

        graph[x][y] = 0;

        dfs(x - 1, y);
        dfs(x + 1, y);
        dfs(x, y - 1);
        dfs(x, y + 1);

        return 0;
    }

    int result = dfs(x_start, y_start);

    if (result)
        printf("Path found!\n");
    else
        printf("No path found.\n");

    return 0;
}