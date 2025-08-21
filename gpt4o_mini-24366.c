//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 9
#define COL 10

typedef struct {
    int parent_i, parent_j;
    int f, g, h;
} Node;

int isSafe(int row, int col, int grid[ROW][COL]) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && grid[row][col] == 1);
}

int heuristic(int row, int col, int dest_row, int dest_col) {
    return abs(row - dest_row) + abs(col - dest_col);
}

void printPath(Node nodeDetails[ROW][COL], int dest_i, int dest_j) {
    printf("Path: ");
    int i = dest_i, j = dest_j;
    while (!(nodeDetails[i][j].parent_i == i && nodeDetails[i][j].parent_j == j)) {
        printf("(%d, %d) <- ", i, j);
        int temp_i = nodeDetails[i][j].parent_i;
        int temp_j = nodeDetails[i][j].parent_j;
        i = temp_i;
        j = temp_j;
    }
    printf("(%d, %d)\n", i, j);
}

void aStarSearch(int grid[ROW][COL], int start_row, int start_col, int dest_row, int dest_col) {
    if (!isSafe(start_row, start_col, grid) || !isSafe(dest_row, dest_col, grid)) {
        printf("Source or destination is not valid\n");
        return;
    }

    bool closedList[ROW][COL] = {false};
    bool openList[ROW][COL] = {false};
    Node nodeDetails[ROW][COL];

    openList[start_row][start_col] = true;
    nodeDetails[start_row][start_col].f = 0;
    nodeDetails[start_row][start_col].g = 0;
    nodeDetails[start_row][start_col].h = 0;
    nodeDetails[start_row][start_col].parent_i = start_row;
    nodeDetails[start_row][start_col].parent_j = start_col;

    int i, j;
    while (true) {
        int min_f = INT_MAX;
        i = j = -1;

        for (int row = 0; row < ROW; row++) {
            for (int col = 0; col < COL; col++) {
                if (openList[row][col] && (nodeDetails[row][col].f < min_f)) {
                    min_f = nodeDetails[row][col].f;
                    i = row;
                    j = col;
                }
            }
        }

        if (i == -1 && j == -1) {
            printf("Failed to find a path\n");
            return;
        }

        if (i == dest_row && j == dest_col) {
            printPath(nodeDetails, dest_row, dest_col);
            return;
        }

        openList[i][j] = false;
        closedList[i][j] = true;

        for (int row_offset = -1; row_offset <= 1; row_offset++) {
            for (int col_offset = -1; col_offset <= 1; col_offset++) {
                if ((row_offset == 0 && col_offset == 0) || abs(row_offset) + abs(col_offset) != 1) {
                    continue;
                }
                int new_i = i + row_offset;
                int new_j = j + col_offset;
                if (isSafe(new_i, new_j, grid) && !closedList[new_i][new_j]) {
                    int g_new = nodeDetails[i][j].g + 1;
                    int h_new = heuristic(new_i, new_j, dest_row, dest_col);
                    int f_new = g_new + h_new;

                    if (!openList[new_i][new_j] || f_new < nodeDetails[new_i][new_j].f) {
                        openList[new_i][new_j] = true;
                        nodeDetails[new_i][new_j].f = f_new;
                        nodeDetails[new_i][new_j].g = g_new;
                        nodeDetails[new_i][new_j].h = h_new;
                        nodeDetails[new_i][new_j].parent_i = i;
                        nodeDetails[new_i][new_j].parent_j = j;
                    }
                }
            }
        }
    }
}

int main() {
    int grid[ROW][COL] = {
        {1, 1, 0, 1, 1, 1, 0, 1, 0, 1},
        {0, 1, 0, 1, 0, 0, 0, 1, 0, 1},
        {0, 1, 0, 1, 1, 1, 0, 1, 1, 1},
        {1, 1, 0, 0, 0, 0, 1, 0, 0, 1},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1, 0, 0, 0, 1, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    };

    int start_row = 0, start_col = 0; // Start position
    int dest_row = 8, dest_col = 9;    // Destination position

    aStarSearch(grid, start_row, start_col, dest_row, dest_col);

    return 0;
}