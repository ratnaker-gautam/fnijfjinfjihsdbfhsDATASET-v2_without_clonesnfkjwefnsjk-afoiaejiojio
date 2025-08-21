//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10
#define INF 99999

typedef struct Node {
    int parent_i, parent_j;
    double f, g, h;
} Node;

typedef struct Point {
    int x, y;
} Point;

Point openList[ROW * COL];
int openListSize = 0;
bool closedList[ROW][COL];

double calculateH(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

bool isSafe(int grid[ROW][COL], int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && grid[row][col] == 0);
}

void aStarPathfinding(int grid[ROW][COL], Point start, Point goal) {
    Node nodes[ROW][COL];
    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++) {
            nodes[i][j].f = INF;
            nodes[i][j].g = INF;
            nodes[i][j].h = INF;
            nodes[i][j].parent_i = -1;
            nodes[i][j].parent_j = -1;
        }

    int i, j;
    nodes[start.x][start.y].g = 0.0;
    nodes[start.x][start.y].h = calculateH(start, goal);
    nodes[start.x][start.y].f = nodes[start.x][start.y].g + nodes[start.x][start.y].h;

    openList[openListSize++] = start;

    while (openListSize > 0) {
        // Find the node with the least f value
        int minIndex = 0;
        for (int k = 1; k < openListSize; k++) {
            if (nodes[openList[k].x][openList[k].y].f < nodes[openList[minIndex].x][openList[minIndex].y].f) {
                minIndex = k;
            }
        }

        Point current = openList[minIndex];
        openList[minIndex] = openList[--openListSize];

        if (current.x == goal.x && current.y == goal.y) {
            printf("Path Found:\n");
            int row = goal.x;
            int col = goal.y;
            while (nodes[row][col].parent_i != -1) {
                printf("(%d, %d) <- ", row, col);
                int tempI = nodes[row][col].parent_i;
                int tempJ = nodes[row][col].parent_j;
                row = tempI;
                col = tempJ;
            }
            printf("(%d, %d)\n", start.x, start.y);
            return;
        }

        closedList[current.x][current.y] = true;

        for (int rowOffset = -1; rowOffset <= 1; rowOffset++) {
            for (int colOffset = -1; colOffset <= 1; colOffset++) {
                if (abs(rowOffset) == abs(colOffset)) continue; // Skip diagonal

                int neighborRow = current.x + rowOffset;
                int neighborCol = current.y + colOffset;

                if (isSafe(grid, neighborRow, neighborCol) && !closedList[neighborRow][neighborCol]) {
                    double gNew = nodes[current.x][current.y].g + 1.0;
                    double hNew = calculateH((Point){neighborRow, neighborCol}, goal);
                    double fNew = gNew + hNew;

                    if (nodes[neighborRow][neighborCol].f == INF || nodes[neighborRow][neighborCol].f > fNew) {
                        nodes[neighborRow][neighborCol].g = gNew;
                        nodes[neighborRow][neighborCol].h = hNew;
                        nodes[neighborRow][neighborCol].f = fNew;
                        nodes[neighborRow][neighborCol].parent_i = current.x;
                        nodes[neighborRow][neighborCol].parent_j = current.y;

                        bool inOpenList = false;
                        for (int k = 0; k < openListSize; k++) {
                            if (openList[k].x == neighborRow && openList[k].y == neighborCol) {
                                inOpenList = true;
                                break;
                            }
                        }

                        if (!inOpenList) {
                            openList[openListSize++] = (Point){neighborRow, neighborCol};
                        }
                    }
                }
            }
        }
    }

    printf("No Path Found!\n");
}

int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 1, 0, 1, 1, 0, 0, 0, 1, 0},
        {0, 0, 0, 0, 1, 1, 1, 1, 1, 0},
        {0, 1, 1, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 1, 1, 1, 0, 1, 0, 0},
        {0, 1, 1, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 1, 1, 1, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 1},
        {0, 1, 1, 1, 1, 1, 0, 1, 0, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    Point start = {0, 0};
    Point goal = {9, 9};

    aStarPathfinding(grid, start, goal);

    return 0;
}