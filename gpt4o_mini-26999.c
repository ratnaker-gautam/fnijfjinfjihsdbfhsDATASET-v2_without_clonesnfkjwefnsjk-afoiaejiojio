//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <math.h>

#define ROW 10
#define COL 10

typedef struct Cell {
    int parent_i, parent_j; // Parents' coordinates
    double f, g, h; // Cost metrics
} Cell;

Cell cellDetails[ROW][COL];

bool isSafe(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

double calculateH(int row, int col, int dest_row, int dest_col) {
    return sqrt((row - dest_row) * (row - dest_row) + (col - dest_col) * (col - dest_col));
}

void tracePath(int dest_i, int dest_j) {
    printf("Path to destination:\n");
    int i = dest_i, j = dest_j;
    while (cellDetails[i][j].parent_i != -1 && cellDetails[i][j].parent_j != -1) {
        printf("-> (%d, %d) ", i, j);
        int temp_i = cellDetails[i][j].parent_i;
        int temp_j = cellDetails[i][j].parent_j;
        i = temp_i;
        j = temp_j;
    }
    printf("\n");
}

void aStar(int grid[ROW][COL], int src_row, int src_col, int dest_row, int dest_col) {
    bool closedList[ROW][COL];
    memset(closedList, false, sizeof(closedList));

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cellDetails[i][j].f = cellDetails[i][j].g = cellDetails[i][j].h = INT_MAX;
            cellDetails[i][j].parent_i = cellDetails[i][j].parent_j = -1;
        }
    }

    cellDetails[src_row][src_col].f = 0.0;
    cellDetails[src_row][src_col].g = 0.0;
    cellDetails[src_row][src_col].h = 0.0;
    
    int openList[ROW * COL][2], openListSize = 0;
    openList[openListSize][0] = src_row;
    openList[openListSize][1] = src_col;
    openListSize++;

    while (openListSize > 0) {
        double min_f = INT_MAX;
        int minIndex = 0;
        
        for (int i = 0; i < openListSize; i++) {
            int row = openList[i][0];
            int col = openList[i][1];
            if (cellDetails[row][col].f < min_f) {
                min_f = cellDetails[row][col].f;
                minIndex = i;
            }
        }

        int curr_row = openList[minIndex][0];
        int curr_col = openList[minIndex][1];
        openList[minIndex][0] = openList[openListSize - 1][0];
        openList[minIndex][1] = openList[openListSize - 1][1];
        openListSize--;

        closedList[curr_row][curr_col] = true;

        if (curr_row == dest_row && curr_col == dest_col) {
            tracePath(dest_row, dest_col);
            return;
        }

        for (int adj_row = -1; adj_row <= 1; adj_row++) {
            for (int adj_col = -1; adj_col <= 1; adj_col++) {
                if (abs(adj_row) == abs(adj_col)) continue; // Skip diagonal

                int new_row = curr_row + adj_row;
                int new_col = curr_col + adj_col;

                if (isSafe(new_row, new_col) && grid[new_row][new_col] == 0 && !closedList[new_row][new_col]) {
                    double g_new = cellDetails[curr_row][curr_col].g + 1.0;
                    double h_new = calculateH(new_row, new_col, dest_row, dest_col);
                    double f_new = g_new + h_new;

                    if (cellDetails[new_row][new_col].f == INT_MAX || cellDetails[new_row][new_col].f > f_new) {
                        cellDetails[new_row][new_col].f = f_new;
                        cellDetails[new_row][new_col].g = g_new;
                        cellDetails[new_row][new_col].h = h_new;
                        cellDetails[new_row][new_col].parent_i = curr_row;
                        cellDetails[new_row][new_col].parent_j = curr_col;

                        bool found = false;
                        for (int i = 0; i < openListSize; i++) {
                            if (openList[i][0] == new_row && openList[i][1] == new_col) {
                                found = true;
                                break;
                            }
                        }

                        if (!found) {
                            openList[openListSize][0] = new_row;
                            openList[openListSize][1] = new_col;
                            openListSize++;
                        }
                    }
                }
            }
        }
    }

    printf("Path doesn't exist!\n");
}

int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 0, 0, 1, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 1, 0, 1},
        {0, 1, 0, 0, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {1, 1, 1, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0}
    };

    int src_row = 0, src_col = 0; // Starting point (0,0)
    int dest_row = 8, dest_col = 9; // Destination point (8,9)
    aStar(grid, src_row, src_col, dest_row, dest_col);

    return 0;
}