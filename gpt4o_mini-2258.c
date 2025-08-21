//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 10
#define COL 10

typedef struct {
    int parent_i, parent_j; // Parent node coordinates
    int f, g, h;            // f = g + h
} Node;

typedef struct {
    int x, y;
} Point;

Node nodes[ROW][COL]; // Node information grid
bool closedList[ROW][COL]; // Closed list
bool openList[ROW][COL]; // Open list

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

void initializeNodes() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            nodes[i][j].f = nodes[i][j].g = nodes[i][j].h = INT_MAX;
            nodes[i][j].parent_i = -1;
            nodes[i][j].parent_j = -1;
            closedList[i][j] = false;
            openList[i][j] = false;
        }
    }
}

bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

bool isDestination(Point point, Point dest) {
    return point.x == dest.x && point.y == dest.y;
}

void tracePath(Point dest) {
    printf("Path to destination:\n");
    int i = dest.x, j = dest.y;
    while (!(nodes[i][j].parent_i == -1 && nodes[i][j].parent_j == -1)) {
        printf("(%d, %d) <- ", i, j);
        int temp_i = nodes[i][j].parent_i;
        int temp_j = nodes[i][j].parent_j;
        i = temp_i;
        j = temp_j;
    }
    printf("Start\n");
}

void aStar(Point start, Point dest, int grid[ROW][COL]) {
    initializeNodes();
    
    int startX = start.x, startY = start.y;
    int destX = dest.x, destY = dest.y;
    
    nodes[startX][startY].g = 0;
    nodes[startX][startY].h = heuristic(start, dest);
    nodes[startX][startY].f = nodes[startX][startY].g + nodes[startX][startY].h;
    
    openList[startX][startY] = true;

    while (1) {
        int minF = INT_MAX, minI = -1, minJ = -1;
        for (int i = 0; i < ROW; i++) {
            for (int j = 0; j < COL; j++) {
                if (openList[i][j] && nodes[i][j].f < minF) {
                    minF = nodes[i][j].f;
                    minI = i;
                    minJ = j;
                }
            }
        }

        if (minI == -1) {
            printf("Path does not exist!\n");
            return;
        }
        
        int current_i = minI;
        int current_j = minJ;

        if (isDestination((Point){current_i, current_j}, dest)) {
            tracePath(dest);
            return;
        }

        openList[current_i][current_j] = false;
        closedList[current_i][current_j] = true;

        int neighbors[8][2] = { { -1, -1 }, { -1, 0 }, { -1, 1 },
                                { 0, -1 },            { 0, 1 },
                                { 1, -1 }, { 1, 0 }, { 1, 1 } };
        
        for (int k = 0; k < 8; k++) {
            int neighborX = current_i + neighbors[k][0];
            int neighborY = current_j + neighbors[k][1];

            if (isValid(neighborX, neighborY) && !closedList[neighborX][neighborY] && grid[neighborX][neighborY] == 0) {
                int gNew = nodes[current_i][current_j].g + 1;
                int hNew = heuristic((Point){neighborX, neighborY}, dest);
                int fNew = gNew + hNew;

                if (!openList[neighborX][neighborY] || fNew < nodes[neighborX][neighborY].f) {
                    nodes[neighborX][neighborY].g = gNew;
                    nodes[neighborX][neighborY].h = hNew;
                    nodes[neighborX][neighborY].f = fNew;
                    nodes[neighborX][neighborY].parent_i = current_i;
                    nodes[neighborX][neighborY].parent_j = current_j;
                    openList[neighborX][neighborY] = true;
                }
            }
        }
    }
}

int main() {
    int grid[ROW][COL] = {
        { 0, 1, 0, 0, 0, 0, 0, 1, 0, 0 },
        { 0, 1, 0, 1, 1, 1, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 0, 1, 0, 0, 0, 0 },
        { 1, 1, 1, 1, 0, 1, 1, 1, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 1, 0 },
        { 0, 1, 1, 1, 1, 1, 0, 1, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 1, 1, 0, 0, 1, 0, 0 },
    };
    
    Point start = { 0, 0 };
    Point dest = { 9, 9 };
    
    aStar(start, dest, grid);
    
    return 0;
}