//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 5
#define COL 5

typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Node;

Node nodes[ROW][COL];

bool isSafe(int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL);
}

double calculateH(int row, int col, int goal_row, int goal_col) {
    return (double)(abs(row - goal_row) + abs(col - goal_col));
}

void tracePath(int start_row, int start_col, int goal_row, int goal_col) {
    int i = goal_row, j = goal_col;
    printf("Path: ");
    while (!(i == start_row && j == start_col)) {
        printf("(%d,%d) <- ", i, j);
        int temp_i = nodes[i][j].parent_i;
        int temp_j = nodes[i][j].parent_j;
        i = temp_i;
        j = temp_j;
    }
    printf("(%d,%d)\n", start_row, start_col);
}

void aStar(int grid[ROW][COL], int start_row, int start_col, int goal_row, int goal_col) {
    bool closedList[ROW][COL] = { false };
    bool openList[ROW][COL] = { false };
    int i, j;

    int openCount = 0;
    int openList_i[ROW * COL], openList_j[ROW * COL];

    nodes[start_row][start_col].g = 0.0;
    nodes[start_row][start_col].h = calculateH(start_row, start_col, goal_row, goal_col);
    nodes[start_row][start_col].f = nodes[start_row][start_col].g + nodes[start_row][start_col].h;
    nodes[start_row][start_col].parent_i = start_row;
    nodes[start_row][start_col].parent_j = start_col;

    openList[start_row][start_col] = true;
    openList_i[openCount] = start_row;
    openList_j[openCount] = start_col;
    openCount++;

    while (openCount > 0) {
        double minF = 1e9;
        int minIndex = -1;

        // Find node with the lowest f in open list
        for (i = 0; i < openCount; i++) {
            if (nodes[openList_i[i]][openList_j[i]].f < minF) {
                minF = nodes[openList_i[i]][openList_j[i]].f;
                minIndex = i;
            }
        }

        // Get the position of the current node
        int current_i = openList_i[minIndex];
        int current_j = openList_j[minIndex];

        if (current_i == goal_row && current_j == goal_col) {
            tracePath(start_row, start_col, goal_row, goal_col);
            return;
        }

        // Remove node from open list and add to closed list
        openCount--;
        for (i = minIndex; i < openCount; i++) {
            openList_i[i] = openList_i[i + 1];
            openList_j[i] = openList_j[i + 1];
        }
        openList[current_i][current_j] = false;
        closedList[current_i][current_j] = true;

        // Directions for moving in 8 possible ways
        int directions[8][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1},
                                 {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};

        // Loop through neighbors
        for (i = 0; i < 8; i++) {
            int neighbor_i = current_i + directions[i][0];
            int neighbor_j = current_j + directions[i][1];

            if (isSafe(neighbor_i, neighbor_j) && 
                !closedList[neighbor_i][neighbor_j] && 
                grid[neighbor_i][neighbor_j] == 0) {
                
                double tentative_g = nodes[current_i][current_j].g + 1.0; // Consider each step cost as 1

                if (!openList[neighbor_i][neighbor_j]) {
                    openList[neighbor_i][neighbor_j] = true;
                    openList_i[openCount] = neighbor_i;
                    openList_j[openCount] = neighbor_j;
                    openCount++;
                } else if (tentative_g >= nodes[neighbor_i][neighbor_j].g) {
                    continue;
                }

                nodes[neighbor_i][neighbor_j].parent_i = current_i;
                nodes[neighbor_i][neighbor_j].parent_j = current_j;
                nodes[neighbor_i][neighbor_j].g = tentative_g;
                nodes[neighbor_i][neighbor_j].h = calculateH(neighbor_i, neighbor_j, goal_row, goal_col);
                nodes[neighbor_i][neighbor_j].f = nodes[neighbor_i][neighbor_j].g + nodes[neighbor_i][neighbor_j].h;
            }
        }
    }

    printf("Path not found!\n");
}

int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 0, 0, 1, 0}
    };

    int start_row = 0, start_col = 0; // Starting coordinate
    int goal_row = 4, goal_col = 4; // Ending coordinate

    aStar(grid, start_row, start_col, goal_row, goal_col);

    return 0;
}