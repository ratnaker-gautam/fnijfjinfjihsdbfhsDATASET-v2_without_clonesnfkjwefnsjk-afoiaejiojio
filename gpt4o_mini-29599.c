//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 10
#define COL 10
#define INF INT_MAX

typedef struct {
    int x, y;
} Point;

typedef struct {
    int distance;
    bool visited;
    Point predecessor;
} Node;

Node grid[ROW][COL];

Point directions[] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };

void initializeGrid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j].distance = INF;
            grid[i][j].visited = false;
            grid[i][j].predecessor.x = -1;
            grid[i][j].predecessor.y = -1;
        }
    }
}

void printGrid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (grid[i][j].visited) {
                printf(" * ");
            } else if (grid[i][j].distance == INF) {
                printf(" # ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

bool isValid(int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL);
}

void dijkstra(Point start, Point end) {
    grid[start.x][start.y].distance = 0;
    Point queue[ROW * COL];
    int front = -1, back = -1;

    queue[++back] = start;

    while (front < back) {
        front++;
        Point current = queue[front];

        if (current.x == end.x && current.y == end.y) {
            break;
        }

        grid[current.x][current.y].visited = true;

        for (int i = 0; i < 4; i++) {
            int newX = current.x + directions[i].x;
            int newY = current.y + directions[i].y;

            if (isValid(newX, newY) && !grid[newX][newY].visited) {
                int newDist = grid[current.x][current.y].distance + 1;

                if (newDist < grid[newX][newY].distance) {
                    grid[newX][newY].distance = newDist;
                    grid[newX][newY].predecessor = current;
                    queue[++back] = (Point) { newX, newY };
                }
            }
        }
    }
}

void printPath(Point end) {
    if (grid[end.x][end.y].distance == INF) {
        printf("No path found!\n");
        return;
    }
    
    Point path[ROW * COL];
    int pathLength = 0;

    for (Point p = end; grid[p.x][p.y].predecessor.x != -1; p = grid[p.x][p.y].predecessor) {
        path[pathLength++] = p;
    }

    printf("Shortest path (in reverse):\n");
    for (int i = pathLength - 1; i >= 0; i--) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

int main() {
    initializeGrid();

    Point start = {0, 0};
    Point end = {7, 7};

    // Place obstacles
    for (int i = 1; i < 9; i++) {
        grid[4][i].distance = INF; // Horizontal barrier
    }
    grid[3][3].distance = INF;

    printf("Initial grid:\n");
    printGrid();

    dijkstra(start, end);

    printf("\nGrid after processing:\n");
    printGrid();

    printPath(end);

    return 0;
}