//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>

#define MAX 100
#define ROW 10
#define COL 10

typedef struct {
    int parent_i, parent_j;
    double f, g, h;
} Node;

typedef struct {
    int x, y;
} Point;

Point path[MAX];
int path_index = 0;

Node nodes[ROW][COL];
bool closedList[ROW][COL];
bool openList[ROW][COL];

// Directions for moving: right, left, down, up, diagonals
int rowChange[] = { 0, 0, 1, -1, 1, -1, -1, 1 };
int colChange[] = { 1, -1, 0, 0, 1, 1, -1, -1 };

// Check if a cell is valid for movement
bool isValid(int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL);
}

// Check if a cell is blocked
bool isBlocked(int grid[ROW][COL], int row, int col) {
    return grid[row][col] == 1;
}

// Calculate the h value (Heuristic)
double calculateH(int row, int col, Point destination) {
    return sqrt((row - destination.x) * (row - destination.x) + (col - destination.y) * (col - destination.y));
}

// A* Pathfind
void aStar(int grid[ROW][COL], Point start, Point destination) {
    if (!isValid(start.x, start.y) || !isValid(destination.x, destination.y) || 
        isBlocked(grid, start.x, start.y) || isBlocked(grid, destination.x, destination.y)) {
        printf("Invalid Start or Destination\n");
        return;
    }

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            nodes[i][j].f = nodes[i][j].g = nodes[i][j].h = INT_MAX;
            closedList[i][j] = false;
            openList[i][j] = false;
        }
    }

    int i = start.x, j = start.y;
    nodes[i][j].g = 0.0;
    nodes[i][j].h = calculateH(i, j, destination);
    nodes[i][j].f = nodes[i][j].h;

    openList[i][j] = true;

    while (1) {
        // Finding the node with the least f value
        double minF = INT_MAX;
        Point current;
        for (i = 0; i < ROW; i++) {
            for (j = 0; j < COL; j++) {
                if (openList[i][j] && nodes[i][j].f < minF) {
                    minF = nodes[i][j].f;
                    current.x = i;
                    current.y = j;
                }
            }
        }
        
        // If destination is reached
        if (current.x == destination.x && current.y == destination.y) {
            path[path_index++] = current;
            while (nodes[current.x][current.y].parent_i != -1) {
                current.x = nodes[current.x][current.y].parent_i;
                current.y = nodes[current.x][current.y].parent_j;
                path[path_index++] = current;
            }
            printf("Path found:\n");
            for (int k = path_index - 1; k >= 0; k--) {
                printf("(%d, %d) ", path[k].x, path[k].y);
            }
            return;
        }

        // Move current node to closed list and process neighbors
        openList[current.x][current.y] = false;
        closedList[current.x][current.y] = true;

        for (int dir = 0; dir < 8; dir++) {
            int newRow = current.x + rowChange[dir];
            int newCol = current.y + colChange[dir];

            if (isValid(newRow, newCol) && !closedList[newRow][newCol] && !isBlocked(grid, newRow, newCol)) {
                double gNew = nodes[current.x][current.y].g + ((dir < 4) ? 1 : 1.414); // 1 for straight, sqrt(2) for diagonal

                if (!openList[newRow][newCol] || gNew < nodes[newRow][newCol].g) {
                    nodes[newRow][newCol].g = gNew;
                    nodes[newRow][newCol].h = calculateH(newRow, newCol, destination);
                    nodes[newRow][newCol].f = nodes[newRow][newCol].g + nodes[newRow][newCol].h;
                    nodes[newRow][newCol].parent_i = current.x;
                    nodes[newRow][newCol].parent_j = current.y;
                    openList[newRow][newCol] = true;
                }
            }
        }
    }
}

int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 0, 0, 1, 0, 1},
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 1, 0, 1, 0, 0, 0, 0, 0}
    };

    Point start = {0, 0};
    Point destination = {7, 9};

    aStar(grid, start, destination);

    return 0;
}