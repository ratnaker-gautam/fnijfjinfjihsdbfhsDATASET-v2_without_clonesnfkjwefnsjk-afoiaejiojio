//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10

#define INF 99999

typedef struct {
    int parent_i, parent_j;
    int f, g, h;
} Node;

int grid[ROW][COL] = {
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
    {0, 1, 1, 1, 0, 1, 0, 1, 1, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 0, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
};

void printPath(Node nodes[][COL], int row, int col) {
    if (nodes[row][col].parent_i == -1 || nodes[row][col].parent_j == -1) {
        return;
    }
    printPath(nodes, nodes[row][col].parent_i, nodes[row][col].parent_j);
    printf(" -> (%d, %d)", row, col);
}

int isValid(int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && grid[row][col] == 0);
}

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2); // Manhattan distance
}

void aStarPathfinding(int startX, int startY, int destX, int destY) {
    if (!isValid(startX, startY) || !isValid(destX, destY)) {
        printf("Invalid Start or Destination\n");
        return;
    }

    Node nodes[ROW][COL];
    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++) {
            nodes[i][j].f = INF;
            nodes[i][j].g = INF;
            nodes[i][j].h = INF;
            nodes[i][j].parent_i = -1;
            nodes[i][j].parent_j = -1;
        }

    int closedList[ROW][COL] = {0};
    nodes[startX][startY].g = 0;
    nodes[startX][startY].h = heuristic(startX, startY, destX, destY);
    nodes[startX][startY].f = nodes[startX][startY].g + nodes[startX][startY].h;

    int openList[ROW * COL][2];
    int openListSize = 0;
    openList[openListSize][0] = startX;
    openList[openListSize][1] = startY;
    openListSize++;

    while (openListSize > 0) {
        int minIndex = -1;
        for (int i = 0; i < openListSize; i++) {
            if (minIndex == -1 || nodes[openList[i][0]][openList[i][1]].f < nodes[openList[minIndex][0]][openList[minIndex][1]].f) {
                minIndex = i;
            }
        }

        int currentX = openList[minIndex][0];
        int currentY = openList[minIndex][1];

        if (currentX == destX && currentY == destY) {
            printf("Path found: ");
            printPath(nodes, currentX, currentY);
            printf(" -> (%d, %d)\n", destX, destY);
            return;
        }
        
        openList[minIndex][0] = openList[openListSize - 1][0];
        openList[minIndex][1] = openList[openListSize - 1][1];
        openListSize--;

        closedList[currentX][currentY] = 1;

        int rowOffsets[] = {-1, 0, 1, 0, -1, -1, 1, 1, -1, 1}; // 8 directions
        int colOffsets[] = {0, -1, 0, 1, -1, -1, 1, 1, 1, -1};

        for (int i = 0; i < 10; i++) {
            int newX = currentX + rowOffsets[i];
            int newY = currentY + colOffsets[i];

            if (isValid(newX, newY) && closedList[newX][newY] == 0) {
                int gNew = nodes[currentX][currentY].g + 1;
                if (gNew < nodes[newX][newY].g) {
                    nodes[newX][newY].g = gNew;
                    nodes[newX][newY].h = heuristic(newX, newY, destX, destY);
                    nodes[newX][newY].f = nodes[newX][newY].g + nodes[newX][newY].h;
                    nodes[newX][newY].parent_i = currentX;
                    nodes[newX][newY].parent_j = currentY;

                    bool alreadyInOpenList = false;
                    for (int j = 0; j < openListSize; j++) {
                        if (openList[j][0] == newX && openList[j][1] == newY) {
                            alreadyInOpenList = true;
                            break;
                        }
                    }

                    if (!alreadyInOpenList) {
                        openList[openListSize][0] = newX;
                        openList[openListSize][1] = newY;
                        openListSize++;
                    }
                }
            }
        }
    }

    printf("Path not found.\n");
}

int main() {
    int startX = 0, startY = 0; // Starting position
    int destX = 9, destY = 9;   // Destination position

    printf("Finding path from (%d, %d) to (%d, %d)\n", startX, startY, destX, destY);
    aStarPathfinding(startX, startY, destX, destY);

    return 0;
}