//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define ROW 10
#define COL 10

typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Node;

typedef struct {
    int x, y;
} Point;

double calculateH(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

void printPath(Point* path, int length) {
    printf("Path:\n");
    for (int i = 0; i < length; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

bool isDestination(int row, int col, Point dest) {
    return (row == dest.x) && (col == dest.y);
}

bool isBlocked(int grid[ROW][COL], int row, int col) {
    return grid[row][col] == 1; // 1 represents a blocked cell
}

void aStar(int grid[ROW][COL], Point start, Point dest) {
    if (!isValid(start.x, start.y) || !isValid(dest.x, dest.y)) {
        printf("Invalid start or destination point\n");
        return;
    }
    if (isBlocked(grid, start.x, start.y) || isBlocked(grid, dest.x, dest.y)) {
        printf("Start or destination point is blocked\n");
        return;
    }

    bool closedList[ROW][COL] = {false};
    Node allNodes[ROW][COL];

    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++)
            allNodes[i][j] = (Node){-1, -1, INFINITY, INFINITY, INFINITY};

    int i = start.x, j = start.y;
    allNodes[i][j].g = 0.0;
    allNodes[i][j].h = calculateH(start, dest);
    allNodes[i][j].f = allNodes[i][j].g + allNodes[i][j].h;

    Point openList[ROW * COL];
    int openListSize = 0;
    openList[openListSize++] = start;

    while (openListSize > 0) {
        double lowestF = INFINITY;
        int lowestIndex = 0;

        for (int index = 0; index < openListSize; index++) {
            Point point = openList[index];
            if (allNodes[point.x][point.y].f < lowestF) {
                lowestF = allNodes[point.x][point.y].f;
                lowestIndex = index;
            }
        }

        Point current = openList[lowestIndex];
        openList[lowestIndex] = openList[--openListSize];
        closedList[current.x][current.y] = true;

        if (isDestination(current.x, current.y, dest)) {
            Point path[ROW * COL];
            int pathLength = 0;

            for (int row = dest.x, col = dest.y; row != -1 && col != -1; ) {
                path[pathLength++] = (Point){row, col};
                int tempRow = allNodes[row][col].parent_i;
                col = allNodes[row][col].parent_j;
                row = tempRow;
            }

            for (int k = pathLength - 1; k >= 0; k--)
                printf("-> (%d, %d) ", path[k].x, path[k].y);
            printf("\n");
            return;
        }

        for (int newRow = -1; newRow <= 1; newRow++) {
            for (int newCol = -1; newCol <= 1; newCol++) {
                if (abs(newRow) + abs(newCol) == 1) { // Allow only cardinal movements
                    int adjRow = current.x + newRow;
                    int adjCol = current.y + newCol;

                    if (isValid(adjRow, adjCol) && !closedList[adjRow][adjCol] && !isBlocked(grid, adjRow, adjCol)) {
                        double gNew = allNodes[current.x][current.y].g + 1.0;
                        double hNew = calculateH((Point){adjRow, adjCol}, dest);
                        double fNew = gNew + hNew;

                        if (allNodes[adjRow][adjCol].g > gNew) {
                            allNodes[adjRow][adjCol].g = gNew;
                            allNodes[adjRow][adjCol].h = hNew;
                            allNodes[adjRow][adjCol].f = fNew;
                            allNodes[adjRow][adjCol].parent_i = current.x;
                            allNodes[adjRow][adjCol].parent_j = current.y;

                            bool inOpenList = false;
                            for (int index = 0; index < openListSize; index++) {
                                if (openList[index].x == adjRow && openList[index].y == adjCol) {
                                    inOpenList = true;
                                    break;
                                }
                            }

                            if (!inOpenList) {
                                openList[openListSize++] = (Point){adjRow, adjCol};
                            }
                        }
                    }
                }
            }
        }
    }

    printf("No path found\n");
}

int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 0, 1, 0, 1, 0},
        {0, 1, 0, 1, 1, 0, 1, 0, 1, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    };

    Point start = {0, 0}; // Starting point
    Point dest = {9, 9};  // Destination point

    aStar(grid, start, dest);

    return 0;
}