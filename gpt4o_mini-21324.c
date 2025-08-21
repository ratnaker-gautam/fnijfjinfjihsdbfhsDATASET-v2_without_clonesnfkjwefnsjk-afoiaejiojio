//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define ROW 10
#define COL 10

typedef struct {
    int row, col;
} Point;

typedef struct {
    Point parent;
    float fCost, gCost, hCost;
    bool walkable;
} Node;

Node grid[ROW][COL];
bool visited[ROW][COL];

float calculateH(Point a, Point b) {
    return sqrt(pow(a.row - b.row, 2) + pow(a.col - b.col, 2));
}

void initializeGrid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j].walkable = true;
            visited[i][j] = false;
            grid[i][j].gCost = grid[i][j].hCost = grid[i][j].fCost = 0;
            grid[i][j].parent.row = -1;
            grid[i][j].parent.col = -1;
        }
    }
    // Add obstacles
    grid[4][5].walkable = false;
    grid[5][5].walkable = false;
    grid[6][5].walkable = false;
    grid[7][5].walkable = false;
}

void printGrid(Point start, Point end) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (i == start.row && j == start.col) {
                printf(" S ");
            } else if (i == end.row && j == end.col) {
                printf(" E ");
            } else if (!grid[i][j].walkable) {
                printf(" # ");
            } else {
                bool isPath = false;
                Point current = (Point){i, j};
                while (current.row != -1 && current.col != -1) {
                    if (current.row == start.row && current.col == start.col) {
                        isPath = true;
                        break;
                    }
                    current = grid[current.row][current.col].parent;
                }
                printf(isPath ? " . " : " . ");
            }
        }
        printf("\n");
    }
}

bool aStar(Point start, Point end) {
    grid[start.row][start.col].gCost = 0;
    grid[start.row][start.col].hCost = calculateH(start, end);
    grid[start.row][start.col].fCost = grid[start.row][start.col].hCost;

    Point openList[ROW * COL];
    int openListSize = 0;

    openList[openListSize++] = start;

    while (openListSize > 0) {
        // Find node with the lowest fCost
        int lowestIndex = -1;
        float lowestCost = INFINITY;

        for (int i = 0; i < openListSize; i++) {
            Point p = openList[i];
            if (grid[p.row][p.col].fCost < lowestCost) {
                lowestCost = grid[p.row][p.col].fCost;
                lowestIndex = i;
            }
        }

        Point current = openList[lowestIndex];
        if (current.row == end.row && current.col == end.col) {
            return true; // Path found
        }

        visited[current.row][current.col] = true;
        openList[lowestIndex] = openList[--openListSize];

        // Explore neighbors
        for (int dRow = -1; dRow <= 1; dRow++) {
            for (int dCol = -1; dCol <= 1; dCol++) {
                if ((dRow == 0 && dCol == 0) || (abs(dRow) == abs(dCol))) continue; // Skip the current node and diagonals

                int newRow = current.row + dRow;
                int newCol = current.col + dCol;

                if (newRow >= 0 && newRow < ROW && newCol >= 0 && newCol < COL && 
                    grid[newRow][newCol].walkable && !visited[newRow][newCol]) {
                    float newGCost = grid[current.row][current.col].gCost + 1;

                    if (newGCost < grid[newRow][newCol].gCost || grid[newRow][newCol].gCost == 0) {
                        grid[newRow][newCol].gCost = newGCost;
                        grid[newRow][newCol].hCost = calculateH((Point){newRow, newCol}, end);
                        grid[newRow][newCol].fCost = grid[newRow][newCol].gCost + grid[newRow][newCol].hCost;
                        grid[newRow][newCol].parent = current;

                        bool inOpenList = false;
                        for (int i = 0; i < openListSize; i++) {
                            if (openList[i].row == newRow && openList[i].col == newCol) {
                                inOpenList = true;
                                break;
                            }
                        }
                        if (!inOpenList) {
                            openList[openListSize++] = (Point){newRow, newCol};
                        }
                    }
                }
            }
        }
    }
    return false; // No path found
}

int main() {
    initializeGrid();

    Point start = {0, 0}; // Start point
    Point end = {9, 9};   // End point

    if (aStar(start, end)) {
        printf("Path found:\n");
        printGrid(start, end);
    } else {
        printf("No path found.\n");
    }

    return 0;
}