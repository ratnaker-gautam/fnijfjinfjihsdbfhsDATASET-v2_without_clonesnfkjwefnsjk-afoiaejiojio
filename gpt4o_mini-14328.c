//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point parent;
    int f, g, h;
} Node;

int grid[MAX][MAX] = {
    {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 1, 0, 1, 1, 1, 0, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 0, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 0, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 0}
};

bool isValid(int row, int col) {
    return (row >= 0 && row < MAX && col >= 0 && col < MAX && grid[row][col] == 0);
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void findPath(Point start, Point end) {
    Node openList[MAX * MAX];
    bool closedList[MAX][MAX] = {false};
    int openCount = 0;

    openList[openCount++] = (Node) {start, 0, 0, heuristic(start, end)};

    while (openCount > 0) {
        int minIndex = 0;
        for (int i = 1; i < openCount; i++) {
            if (openList[i].f < openList[minIndex].f) {
                minIndex = i;
            }
        }

        Node currentNode = openList[minIndex];
        if (currentNode.parent.x == end.x && currentNode.parent.y == end.y) {
            printf("Path Found:\n");
            Point path[MAX];
            int pathLength = 0;
            while (currentNode.parent.x != start.x || currentNode.parent.y != start.y) {
                path[pathLength++] = currentNode.parent;
                int tempX = currentNode.parent.x;
                int tempY = currentNode.parent.y;
                currentNode = openList[(tempX * MAX) + tempY];
            }
            path[pathLength++] = start;

            for (int i = pathLength - 1; i >= 0; i--) {
                printf("(%d, %d)\n", path[i].x, path[i].y);
            }
            return;
        }

        // Remove from open list and add to closed list
        openList[minIndex] = openList[--openCount];
        closedList[currentNode.parent.x][currentNode.parent.y] = true;

        // Generate successors
        Point directions[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (int i = 0; i < 4; i++) {
            Point newPoint = {currentNode.parent.x + directions[i].x, currentNode.parent.y + directions[i].y};

            if (isValid(newPoint.x, newPoint.y) && !closedList[newPoint.x][newPoint.y]) {
                Node successor = {newPoint, currentNode.g + 1, currentNode.g + 1, heuristic(newPoint, end)};

                // Check if this node is already in the open list
                bool inOpenList = false;
                for (int j = 0; j < openCount; j++) {
                    if (openList[j].parent.x == successor.parent.x && openList[j].parent.y == successor.parent.y) {
                        inOpenList = true;
                        if (successor.g < openList[j].g) {
                            openList[j].g = successor.g;
                            openList[j].f = successor.g + successor.h;
                            openList[j].parent = currentNode.parent; // Update parent
                        }
                    }
                }

                if (!inOpenList) {
                    successor.f = successor.g + successor.h;
                    openList[openCount++] = successor;
                }
            }
        }
    }

    printf("No Path Found.\n");
}

int main() {
    Point start = {0, 0};
    Point end = {9, 9};
    findPath(start, end);
    return 0;
}