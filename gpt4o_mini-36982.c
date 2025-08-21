//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define ROW 10
#define COL 10

typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Node;

typedef struct {
    int x, y, cost;
} Point;

Node nodeDetails[ROW][COL];
bool closedList[ROW][COL];
bool openList[ROW][COL];

Point direction[4] = { {1, 0, 1}, {0, 1, 1}, {-1, 0, 1}, {0, -1, 1} };

double calculateH(int x1, int y1, int x2, int y2) {
    return fabs(x1 - x2) + fabs(y1 - y2); // Manhattan Distance
}

void setNodeValues(int i, int j, int destX, int destY, int startX, int startY) {
    nodeDetails[i][j].g = (nodeDetails[startX][startY].g + direction[0].cost);
    nodeDetails[i][j].h = calculateH(i, j, destX, destY);
    nodeDetails[i][j].f = nodeDetails[i][j].g + nodeDetails[i][j].h;
}

bool isValid(int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL);
}

bool isDestination(int row, int col, Point dest) {
    return row == dest.x && col == dest.y;
}

bool isBlocked(int row, int col, int grid[ROW][COL]) {
    return grid[row][col] == 1; // 1 represents blocked cell
}

void tracePath(Point dest) {
    int row = dest.x;
    int col = dest.y;

    while (!(nodeDetails[row][col].parent_i == row && nodeDetails[row][col].parent_j == col)) {
        printf("(%d, %d) <- ", row, col);
        int temp_row = nodeDetails[row][col].parent_i;
        int temp_col = nodeDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }
    printf("(%d, %d)\n", row, col);
}

void aStar(int grid[ROW][COL], Point start, Point dest) {
    int i, j;
    
    memset(closedList, false, sizeof(closedList));
    memset(openList, false, sizeof(openList));

    for (i = 0; i < ROW; i++)
        for (j = 0; j < COL; j++)
            nodeDetails[i][j].f = nodeDetails[i][j].g = nodeDetails[i][j].h = 0;

    nodeDetails[start.x][start.y].g = 0;
    nodeDetails[start.x][start.y].h = 0;
    nodeDetails[start.x][start.y].f = 0;
    nodeDetails[start.x][start.y].parent_i = start.x;
    nodeDetails[start.x][start.y].parent_j = start.y;

    openList[start.x][start.y] = true;

    int openListCount = 0, currentRow, currentCol;

    while (true) {
        double minF = INFINITY;
        for (i = 0; i < ROW; i++) {
            for (j = 0; j < COL; j++) {
                if (openList[i][j] && (nodeDetails[i][j].f < minF)) {
                    minF = nodeDetails[i][j].f;
                    currentRow = i;
                    currentCol = j;
                }
            }
        }

        if (isDestination(currentRow, currentCol, dest)) {
            printf("Path found: ");
            tracePath(dest);
            return;
        }

        openList[currentRow][currentCol] = false;
        closedList[currentRow][currentCol] = true;

        for (i = 0; i < 4; i++) {
            int newRow = currentRow + direction[i].x;
            int newCol = currentCol + direction[i].y;

            if (isValid(newRow, newCol) && !closedList[newRow][newCol] && !isBlocked(newRow, newCol, grid)) {
                if (!openList[newRow][newCol] || nodeDetails[newRow][newCol].g > nodeDetails[currentRow][currentCol].g + direction[i].cost) {
                    setNodeValues(newRow, newCol, dest.x, dest.y, currentRow, currentCol);
                    nodeDetails[newRow][newCol].parent_i = currentRow;
                    nodeDetails[newRow][newCol].parent_j = currentCol;
                    openList[newRow][newCol] = true;
                }
            }
        }
    }
}

int main() {
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 1, 0, 1, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 1, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {1, 1, 1, 1, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 0, 1, 1, 0, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 1, 1, 1, 0}
    };

    Point start = {0, 0};
    Point dest = {7, 9};

    aStar(grid, start, dest);
    return 0;
}