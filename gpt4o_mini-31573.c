//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: realistic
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

typedef struct {
    int x, y;
} Point;

Point waypoints[ROW][COL];

void initializeWaypoints() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            waypoints[i][j].x = i;
            waypoints[i][j].y = j;
        }
    }
}

bool isValid(int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL);
}

bool isDestination(int row, int col, Point dest) {
    return row == dest.x && col == dest.y;
}

double calculateH(int row, int col, Point dest) {
    return (double)(abs(row - dest.x) + abs(col - dest.y));
}

void tracePath(Node nodeDetails[ROW][COL], Point dest) {
    int row = dest.x;
    int col = dest.y;
    
    printf("Path: ");
    while (!(nodeDetails[row][col].parent_i == row && nodeDetails[row][col].parent_j == col)) {
        printf("(%d, %d) <- ", row, col);
        int temp_row = nodeDetails[row][col].parent_i;
        col = nodeDetails[row][col].parent_j;
        row = temp_row;
    }
    printf("(%d, %d)\n\n", row, col);
}

void aStar(Point start, Point dest, int grid[ROW][COL]) {
    if (!isValid(start.x, start.y) || !isValid(dest.x, dest.y)) {
        printf("Invalid start or destination point.\n");
        return;
    }
    
    if (grid[start.x][start.y] == 1 || grid[dest.x][dest.y] == 1) {
        printf("Start or destination is an obstacle.\n");
        return;
    }

    bool closedList[ROW][COL] = { false };
    bool openList[ROW][COL] = { false };
    Node nodeDetails[ROW][COL];

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            nodeDetails[i][j].f = nodeDetails[i][j].g = nodeDetails[i][j].h = 0;
            nodeDetails[i][j].parent_i = -1;
            nodeDetails[i][j].parent_j = -1;
        }
    }

    int i = start.x, j = start.y;
    nodeDetails[i][j].g = 0.0;
    nodeDetails[i][j].h = calculateH(i, j, dest);
    nodeDetails[i][j].f = nodeDetails[i][j].g + nodeDetails[i][j].h;
    openList[i][j] = true;

    while (true) {
        double min_f = INFINITY;
        int currentRow = -1, currentCol = -1;

        for (int x = 0; x < ROW; x++) {
            for (int y = 0; y < COL; y++) {
                if (openList[x][y] && nodeDetails[x][y].f < min_f) {
                    min_f = nodeDetails[x][y].f;
                    currentRow = x;
                    currentCol = y;
                }
            }
        }
        
        if (currentRow == -1) {
            printf("Path not found.\n");
            return;
        }

        if (isDestination(currentRow, currentCol, dest)) {
            tracePath(nodeDetails, dest);
            return;
        }

        openList[currentRow][currentCol] = false;
        closedList[currentRow][currentCol] = true;

        for (int newRow = -1; newRow <= 1; newRow++) {
            for (int newCol = -1; newCol <= 1; newCol++) {
                if (abs(newRow) + abs(newCol) == 1) {
                    int nextRow = currentRow + newRow;
                    int nextCol = currentCol + newCol;

                    if (isValid(nextRow, nextCol) && !closedList[nextRow][nextCol] && grid[nextRow][nextCol] != 1) {
                        double newG = nodeDetails[currentRow][currentCol].g + 1.0;
                        if (!openList[nextRow][nextCol] || newG < nodeDetails[nextRow][nextCol].g) {
                            nodeDetails[nextRow][nextCol].g = newG;
                            nodeDetails[nextRow][nextCol].h = calculateH(nextRow, nextCol, dest);
                            nodeDetails[nextRow][nextCol].f = nodeDetails[nextRow][nextCol].g + nodeDetails[nextRow][nextCol].h;
                            nodeDetails[nextRow][nextCol].parent_i = currentRow;
                            nodeDetails[nextRow][nextCol].parent_j = currentCol;
                            openList[nextRow][nextCol] = true;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    initializeWaypoints();
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0, 0, 1, 0, 1, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 0, 1, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 1, 1, 1, 0, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 1, 1, 0},
        {0, 1, 1, 1, 1, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 0, 1, 1, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0}
    };

    Point start = {0, 0};
    Point dest = {7, 8};

    printf("Starting A* pathfinding from (%d, %d) to (%d, %d)\n", start.x, start.y, dest.x, dest.y);
    aStar(start, dest, grid);

    return 0;
}