//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define ROW 10
#define COL 10

#define INF 1e9

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point parent;
    float f, g, h;
    bool walkable;
} Node;

Node grid[ROW][COL];

// Directions for moving in 8 possible ways (N, S, E, W, NE, NW, SE, SW)
int directions[8][2] = {
    {0, 1}, {1, 0}, {0, -1}, {-1, 0}, 
    {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
};

void initGrid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j].walkable = true; // All nodes are walkable by default
            grid[i][j].f = INF;
            grid[i][j].g = INF;
            grid[i][j].h = 0;
            grid[i][j].parent.x = -1;
            grid[i][j].parent.y = -1;
        }
    }

    // Create obstacles
    for (int i = 2; i < 5; i++)
        for (int j = 3; j < 8; j++)
            grid[i][j].walkable = false;
}

float heuristic(Point a, Point b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

bool isValid(Point pt) {
    return (pt.x >= 0 && pt.x < ROW && pt.y >= 0 && pt.y < COL && grid[pt.x][pt.y].walkable);
}

void displayPath(Point start, Point end) {
    Point current = end;
    
    while (!(current.x == start.x && current.y == start.y)) {
        printf("-> (%d, %d) ", current.x, current.y);
        current = grid[current.x][current.y].parent;
    }
    printf("-> (%d, %d)\n", start.x, start.y);
}

void aStar(Point start, Point end) {
    grid[start.x][start.y].g = 0;
    grid[start.x][start.y].f = heuristic(start, end);
    
    bool closedSet[ROW][COL] = { false };
    Point openSet[ROW * COL];
    int openSetSize = 0;

    openSet[openSetSize++] = start;

    while (openSetSize > 0) {
        Point current = openSet[0];
        for (int i = 1; i < openSetSize; i++) {
            if (grid[openSet[i].x][openSet[i].y].f < grid[current.x][current.y].f) {
                current = openSet[i];
            }
        }

        if (current.x == end.x && current.y == end.y) {
            printf("Path: ");
            displayPath(start, end);
            return;
        }

        // Remove current from openSet
        for (int i = 0; i < openSetSize; i++) {
            if (openSet[i].x == current.x && openSet[i].y == current.y) {
                openSet[i] = openSet[--openSetSize];
                break;
            }
        }

        closedSet[current.x][current.y] = true;

        for (int i = 0; i < 8; i++) {
            Point neighbor = { current.x + directions[i][0], current.y + directions[i][1] };

            if (!isValid(neighbor) || closedSet[neighbor.x][neighbor.y]) {
                continue;
            }

            float tentative_g = grid[current.x][current.y].g + 1;

            if (tentative_g < grid[neighbor.x][neighbor.y].g) {
                grid[neighbor.x][neighbor.y].parent = current;
                grid[neighbor.x][neighbor.y].g = tentative_g;
                grid[neighbor.x][neighbor.y].h = heuristic(neighbor, end);
                grid[neighbor.x][neighbor.y].f = grid[neighbor.x][neighbor.y].g + grid[neighbor.x][neighbor.y].h;

                bool inOpenSet = false;
                for (int j = 0; j < openSetSize; j++) {
                    if (openSet[j].x == neighbor.x && openSet[j].y == neighbor.y) {
                        inOpenSet = true;
                        break;
                    }
                }
                if (!inOpenSet) {
                    openSet[openSetSize++] = neighbor;
                }
            }
        }
    }
    printf("No path found.\n");
}

int main() {
    initGrid();
    Point start = {0, 0};
    Point end = {7, 7};

    aStar(start, end);

    return 0;
}