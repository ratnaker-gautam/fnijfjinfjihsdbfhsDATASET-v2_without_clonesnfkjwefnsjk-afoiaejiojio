//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10

typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Node;

int isSafe(int grid[ROW][COL], int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && grid[row][col] == 0);
}

double calculateH(int row, int col, int dest_row, int dest_col) {
    return fabs(row - dest_row) + fabs(col - dest_col);
}

void printPath(int path[ROW][COL]) {
    printf("Path Found:\n");
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (path[i][j] == 1) {
                printf(" * "); // This symbol represents the path
            } else if (path[i][j] == 0) {
                printf(" . "); // Empty space
            } else {
                printf(" # "); // Obstacle
            }
        }
        printf("\n");
    }
}

bool aStar(int grid[ROW][COL], int startRow, int startCol, int destRow, int destCol) {
    Node nodes[ROW][COL];

    bool closedList[ROW][COL] = {false};
    bool openList[ROW][COL] = {false};

    int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };
    
    openList[startRow][startCol] = true;
    
    nodes[startRow][startCol].g = 0;
    nodes[startRow][startCol].h = calculateH(startRow, startCol, destRow, destCol);
    nodes[startRow][startCol].f = nodes[startRow][startCol].g + nodes[startRow][startCol].h;

    while (true) {
        double min_f = INFINITY;
        int min_i = -1, min_j = -1;

        // Find the node with the minimum f in the open list
        for (int i = 0; i < ROW; i++) {
            for (int j = 0; j < COL; j++) {
                if (openList[i][j] && nodes[i][j].f < min_f) {
                    min_f = nodes[i][j].f;
                    min_i = i; min_j = j;
                }
            }
        }

        // If destination is reached, reconstruct path
        if (min_i == destRow && min_j == destCol) {
            int path[ROW][COL] = {0};
            while (min_i != startRow || min_j != startCol) {
                path[min_i][min_j] = 1; // mark path
                int temp_i = nodes[min_i][min_j].parent_i;
                int temp_j = nodes[min_i][min_j].parent_j;
                min_i = temp_i; min_j = temp_j;
            }
            path[startRow][startCol] = 1; // mark start
            printPath(path);
            return true;
        }

        // If open list is empty, path not found
        if (min_i == -1) {
            printf("No Path Found!\n");
            return false;
        }

        // Move the current node to the closed list
        openList[min_i][min_j] = false;
        closedList[min_i][min_j] = true;

        // Loop through adjacent cells
        for (int direction = 0; direction < 4; direction++) {
            int new_i = min_i + directions[direction][0];
            int new_j = min_j + directions[direction][1];

            if (isSafe(grid, new_i, new_j) && !closedList[new_i][new_j]) {
                double g_new = nodes[min_i][min_j].g + 1;
                double h_new = calculateH(new_i, new_j, destRow, destCol);
                double f_new = g_new + h_new;

                if (!openList[new_i][new_j] || f_new < nodes[new_i][new_j].f) {
                    nodes[new_i][new_j].f = f_new;
                    nodes[new_i][new_j].g = g_new;
                    nodes[new_i][new_j].h = h_new;
                    nodes[new_i][new_j].parent_i = min_i;
                    nodes[new_i][new_j].parent_j = min_j;

                    if (!openList[new_i][new_j])
                        openList[new_i][new_j] = true; // Add to open list
                }
            }
        }
    }
}

int main() {
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 0, 0, 1, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 0, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 1, 1, 1, 1, 1, 0, 0, 0}
    };

    int startRow = 0, startCol = 0;
    int destRow = 9, destCol = 9;

    printf("Starting Pathfinding from (%d, %d) to (%d, %d)...\n", startRow, startCol, destRow, destCol);
    if (!aStar(grid, startRow, startCol, destRow, destCol)) {
        printf("Pathfinding was not successful. Need more energy!\n");
    }

    return 0;
}