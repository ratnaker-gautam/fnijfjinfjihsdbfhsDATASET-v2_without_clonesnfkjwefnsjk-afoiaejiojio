//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define ROW 10
#define COL 10

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point point;
    int parentX;
    int parentY;
    int f, g, h;
} Node;

Node nodes[ROW][COL];
bool closedList[ROW][COL];
bool openList[ROW][COL];

int calculateH(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void initializeNodes() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            nodes[i][j].point.x = i;
            nodes[i][j].point.y = j;
            nodes[i][j].f = nodes[i][j].g = nodes[i][j].h = 0;
            nodes[i][j].parentX = -1;
            nodes[i][j].parentY = -1;
            closedList[i][j] = false;
            openList[i][j] = false;
        }
    }
}

void printPath(Point destination) {
    Point path[ROW * COL];
    int pathIndex = 0;

    while (destination.x != -1 && destination.y != -1) {
        path[pathIndex++] = destination;
        int tempX = nodes[destination.x][destination.y].parentX;
        int tempY = nodes[destination.x][destination.y].parentY;
        destination.x = tempX;
        destination.y = tempY;
    }

    printf("Yay! We found a path:\n");
    for (int i = pathIndex - 1; i >= 0; i--) {
        printf("-> (%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

bool aStar(Point start, Point end) {
    openList[start.x][start.y] = true;

    nodes[start.x][start.y].g = 0;
    nodes[start.x][start.y].h = calculateH(start, end);
    nodes[start.x][start.y].f = nodes[start.x][start.y].g + nodes[start.x][start.y].h;

    while (true) {
        int minF = 9999;
        Point current = { -1, -1 };

        // Find node with least f value
        for (int i = 0; i < ROW; i++) {
            for (int j = 0; j < COL; j++) {
                if (openList[i][j] && nodes[i][j].f < minF) {
                    minF = nodes[i][j].f;
                    current.x = i;
                    current.y = j;
                }
            }
        }

        // Destination found
        if (current.x == end.x && current.y == end.y) {
            printf("Path found! Hooray!\n");
            printPath(end);
            return true;
        }

        // No more nodes to evaluate
        if (current.x == -1) {
            printf("Oh no! No path exists!\n");
            return false;
        }

        openList[current.x][current.y] = false;
        closedList[current.x][current.y] = true;

        // Check neighbors
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (abs(i) == abs(j)) continue; // Skip diagonals

                int neighborX = current.x + i;
                int neighborY = current.y + j;

                // Ensure the neighbor is within bounds
                if (neighborX >= 0 && neighborX < ROW && neighborY >= 0 && neighborY < COL) {
                    if (closedList[neighborX][neighborY]) continue; // Not considering closed nodes

                    int gCost = nodes[current.x][current.y].g + 1;
                    if (!openList[neighborX][neighborY] || gCost < nodes[neighborX][neighborY].g) {
                        nodes[neighborX][neighborY].g = gCost;
                        nodes[neighborX][neighborY].h = calculateH((Point){neighborX, neighborY}, end);
                        nodes[neighborX][neighborY].f = nodes[neighborX][neighborY].g + nodes[neighborX][neighborY].h;
                        nodes[neighborX][neighborY].parentX = current.x;
                        nodes[neighborX][neighborY].parentY = current.y;

                        openList[neighborX][neighborY] = true;
                    }
                }
            }
        }
    }
}

int main() {
    Point start = {0, 0}; // Start position
    Point end = {7, 7};   // Finish position

    initializeNodes();

    // Let's start our cheerful pathfinding adventure!
    printf("Starting Point: (%d, %d)\n", start.x, start.y);
    printf("Destination Point: (%d, %d)\n", end.x, end.y);
    
    bool pathExists = aStar(start, end);
    
    if (!pathExists) {
        printf("Sad face! No path was found between start and destination!\n");
    }

    return 0;
}