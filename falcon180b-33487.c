//Falcon-180B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define NO_PARENT -1

struct Node {
    int x, y;
    int g, h, f;
    int parent;
};

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

void print_path(int x, int y, int parent[100][100], int n, int m) {
    if (parent[x][y] == NO_PARENT)
        return;
    print_path(parent[x][y] / m, parent[x][y] % m, parent, n, m);
    printf("(%d,%d) ", x, y);
}

void AStarSearch(int start_x, int start_y, int goal_x, int goal_y, int grid[100][100], int n, int m) {
    int open_list[100][100] = {{0}};
    int closed_list[100][100] = {{0}};
    int parent[100][100] = {{0}};

    int start = start_x * m + start_y;
    int goal = goal_x * m + goal_y;

    open_list[start][0] = 0;
    open_list[0][start] = 0;

    while (open_list[start][0]!= INT_MAX && start!= goal) {
        int curr = -1;
        int min_f = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (open_list[i][0] < min_f &&!closed_list[i][0]) {
                min_f = open_list[i][0];
                curr = i;
            }
        }

        closed_list[curr][0] = 1;

        for (int i = 0; i < n; i++) {
            int new_g = open_list[curr][0] + heuristic(curr / m, curr % m, i / m, i % m);

            if (new_g < open_list[i][0]) {
                open_list[i][0] = new_g;
                parent[i][0] = curr;
            }
        }
    }

    print_path(goal_x, goal_y, parent, n, m);
}

int main() {
    int n, m;
    printf("Enter the number of rows and columns in the grid: ");
    scanf("%d%d", &n, &m);

    int grid[100][100] = {{0}};

    printf("Enter the grid values:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &grid[i][j]);
        }
    }

    int start_x, start_y, goal_x, goal_y;
    printf("Enter the starting and ending points:\n");
    scanf("%d%d%d%d", &start_x, &start_y, &goal_x, &goal_y);

    AStarSearch(start_x, start_y, goal_x, goal_y, grid, n, m);

    return 0;
}