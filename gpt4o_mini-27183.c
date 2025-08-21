//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: light-weight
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

Node nodeDetails[ROW][COL];
bool closedList[ROW][COL];
bool openList[ROW][COL];

Point path[ROW * COL];
int path_index = 0;

double calculateH(int row, int col, Point dest) {
    return sqrt((row - dest.x) * (row - dest.x) + (col - dest.y) * (col - dest.y));
}

void tracePath(Point dest) {
    int i = dest.x, j = dest.y;
    while (nodeDetails[i][j].parent_i != -1 && nodeDetails[i][j].parent_j != -1) {
        path[path_index++] = (Point){i, j};
        int temp_i = nodeDetails[i][j].parent_i;
        int temp_j = nodeDetails[i][j].parent_j;
        i = temp_i;
        j = temp_j;
    }
    path[path_index++] = (Point){i, j};
}

void printPath(Point dest) {
    printf("Path from start to destination:\n");
    for (int i = path_index - 1; i >= 0; i--) {
        printf("-> (%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

bool isSafe(int row, int col, int grid[ROW][COL]) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL) && (grid[row][col] == 0);
}

void aStarPathfinding(int grid[ROW][COL], Point start, Point dest) {
    if (!isSafe(start.x, start.y, grid) || !isSafe(dest.x, dest.y, grid)) {
        printf("Invalid start or destination point.\n");
        return;
    }

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            nodeDetails[i][j].f = nodeDetails[i][j].g = nodeDetails[i][j].h = 0;
            nodeDetails[i][j].parent_i = nodeDetails[i][j].parent_j = -1;
            openList[i][j] = closedList[i][j] = false;
        }
    }

    openList[start.x][start.y] = true;
    nodeDetails[start.x][start.y].g = 0.0;
    nodeDetails[start.x][start.y].h = calculateH(start.x, start.y, dest);
    nodeDetails[start.x][start.y].f = nodeDetails[start.x][start.y].g + nodeDetails[start.x][start.y].h;

    int i, j, new_i, new_j;
    while (true) {
        double min_f = INFINITY;
        for (int row = 0; row < ROW; row++) {
            for (int col = 0; col < COL; col++) {
                if (openList[row][col] && nodeDetails[row][col].f < min_f) {
                    min_f = nodeDetails[row][col].f;
                    i = row;
                    j = col;
                }
            }
        }

        if (min_f == INFINITY) {
            printf("No path found!\n");
            return;
        }

        if (i == dest.x && j == dest.y) {
            tracePath(dest);
            printPath(dest);
            return;
        }

        openList[i][j] = false;
        closedList[i][j] = true;

        int rowOffsets[] = {-1, 0, 0, 1, -1, -1, 1, 1};
        int colOffsets[] = {0, -1, 1, 0, -1, 1, -1, 1};

        for (int k = 0; k < 8; k++) {
            new_i = i + rowOffsets[k];
            new_j = j + colOffsets[k];

            if (isSafe(new_i, new_j, grid) && !closedList[new_i][new_j]) {
                double new_g = nodeDetails[i][j].g + ((k < 4) ? 1.0 : sqrt(2));
                if (!openList[new_i][new_j] || new_g < nodeDetails[new_i][new_j].g) {
                    nodeDetails[new_i][new_j].g = new_g;
                    nodeDetails[new_i][new_j].h = calculateH(new_i, new_j, dest);
                    nodeDetails[new_i][new_j].f = nodeDetails[new_i][new_j].g + nodeDetails[new_i][new_j].h;
                    nodeDetails[new_i][new_j].parent_i = i;
                    nodeDetails[new_i][new_j].parent_j = j;
                    openList[new_i][new_j] = true;
                }
            }
        }
    }
}

int main() {
    int grid[ROW][COL] = {
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 1, 0},
        {0, 1, 1, 1, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    Point start = {0, 0};
    Point dest = {9, 9};

    aStarPathfinding(grid, start, dest);

    return 0;
}