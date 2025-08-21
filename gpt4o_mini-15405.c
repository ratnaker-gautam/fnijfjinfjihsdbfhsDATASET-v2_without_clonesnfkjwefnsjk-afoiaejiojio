//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>

#define ROW 10
#define COL 10

typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Node;

Node nodes[ROW][COL];

void initializeNodes() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            nodes[i][j].parent_i = -1;
            nodes[i][j].parent_j = -1;
            nodes[i][j].f = nodes[i][j].g = nodes[i][j].h = 0;
        }
    }
}

double heuristic(int row, int col, int target_row, int target_col) {
    return abs(row - target_row) + abs(col - target_col);
}

bool isSafe(int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL);
}

void aStar(int grid[ROW][COL], int start[2], int target[2]) {
    if (!isSafe(start[0], start[1]) || !isSafe(target[0], target[1])) {
        printf("Invalid start or target position.\n");
        return;
    }

    int closedList[ROW][COL] = { {0} }; 
    int openList[ROW][COL] = { {0} }; 
    int i, j;
    int current_i = start[0], current_j = start[1];
    
    nodes[current_i][current_j].g = 0;
    nodes[current_i][current_j].h = heuristic(current_i, current_j, target[0], target[1]);
    nodes[current_i][current_j].f = nodes[current_i][current_j].g + nodes[current_i][current_j].h;
    openList[current_i][current_j] = 1;

    while (1) {
        double min_f = INT_MAX;
        for (i = 0; i < ROW; i++)
            for (j = 0; j < COL; j++)
                if (openList[i][j] && nodes[i][j].f < min_f) {
                    min_f = nodes[i][j].f;
                    current_i = i;
                    current_j = j;
                }

        openList[current_i][current_j] = 0;
        closedList[current_i][current_j] = 1;

        if (current_i == target[0] && current_j == target[1]) {
            printf("Path found:\n");
            int path_row = target[0], path_col = target[1];
            while (path_row != start[0] || path_col != start[1]) {
                printf("(%d, %d) <- ", path_row, path_col);
                path_row = nodes[path_row][path_col].parent_i;
                path_col = nodes[path_row][path_col].parent_j;
            }
            printf("(%d, %d)\n", start[0], start[1]);
            return;
        }

        int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (i = 0; i < 4; i++) {
            int new_i = current_i + directions[i][0];
            int new_j = current_j + directions[i][1];

            if (isSafe(new_i, new_j) && grid[new_i][new_j] == 0 && closedList[new_i][new_j] == 0) {
                double new_g = nodes[current_i][current_j].g + 1;
                if (new_g < nodes[new_i][new_j].g || openList[new_i][new_j] == 0) {
                    nodes[new_i][new_j].g = new_g;
                    nodes[new_i][new_j].h = heuristic(new_i, new_j, target[0], target[1]);
                    nodes[new_i][new_j].f = nodes[new_i][new_j].g + nodes[new_i][new_j].h;
                    nodes[new_i][new_j].parent_i = current_i;
                    nodes[new_i][new_j].parent_j = current_j;
                    openList[new_i][new_j] = 1;
                }
            }
        }
    }
}

int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    };

    initializeNodes();

    int start[2] = {0, 0};   // Starting point
    int target[2] = {8, 8};  // Target point

    aStar(grid, start, target);

    return 0;
}