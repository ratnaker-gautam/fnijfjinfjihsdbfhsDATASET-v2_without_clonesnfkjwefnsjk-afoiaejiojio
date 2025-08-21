//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node parent;
    float gCost;
    float hCost;
    float fCost;
    bool walkable;
} NodeInfo;

NodeInfo grid[WIDTH][HEIGHT];

void initializeGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].walkable = true; // All nodes are walkable by default
            grid[i][j].gCost = 0;
            grid[i][j].hCost = 0;
            grid[i][j].fCost = 0;
            grid[i][j].parent.x = -1;
            grid[i][j].parent.y = -1;
        }
    }

    // Example: Mark some nodes as non-walkable
    grid[3][3].walkable = false;
    grid[3][4].walkable = false;
    grid[3][5].walkable = false;
}

float heuristic(Node a, Node b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

void printPath(Node end) {
    Node currentNode = end;
    while (currentNode.x != -1 && currentNode.y != -1) {
        printf("(%d, %d) <- ", currentNode.x, currentNode.y);
        currentNode = grid[currentNode.x][currentNode.y].parent;
    }
    printf("Start\n");
}

void aStar(Node start, Node end) {
    bool openSet[WIDTH][HEIGHT] = {false};
    Node openList[WIDTH * HEIGHT];
    int openListSize = 0;

    openList[openListSize++] = start;
    openSet[start.x][start.y] = true;

    while (openListSize > 0) {
        int lowestIndex = -1;

        for (int i = 0; i < openListSize; i++) {
            if (lowestIndex == -1 || (grid[openList[i].x][openList[i].y].fCost < grid[openList[lowestIndex].x][openList[lowestIndex].y].fCost)) {
                lowestIndex = i;
            }
        }

        Node current = openList[lowestIndex];

        if (current.x == end.x && current.y == end.y) {
            printf("Path found!\n");
            printPath(current);
            return;
        }

        openList[lowestIndex] = openList[--openListSize];
        openSet[current.x][current.y] = false;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (dx == 0 && dy == 0) continue;
                if (abs(dx) + abs(dy) != 1) continue; // Only consider direct neighbors

                Node neighbor = {current.x + dx, current.y + dy};

                if (neighbor.x < 0 || neighbor.x >= WIDTH || neighbor.y < 0 || neighbor.y >= HEIGHT || !grid[neighbor.x][neighbor.y].walkable) {
                    continue;
                }

                float tentativeGCost = grid[current.x][current.y].gCost + 1;

                if (tentativeGCost < grid[neighbor.x][neighbor.y].gCost || grid[neighbor.x][neighbor.y].parent.x == -1) {
                    grid[neighbor.x][neighbor.y].gCost = tentativeGCost;
                    grid[neighbor.x][neighbor.y].hCost = heuristic(neighbor, end);
                    grid[neighbor.x][neighbor.y].fCost = grid[neighbor.x][neighbor.y].gCost + grid[neighbor.x][neighbor.y].hCost;
                    grid[neighbor.x][neighbor.y].parent = current;

                    if (!openSet[neighbor.x][neighbor.y]) {
                        openList[openListSize++] = neighbor;
                        openSet[neighbor.x][neighbor.y] = true;
                    }
                }
            }
        }
    }

    printf("No Path Found\n");
}

int main() {
    initializeGrid();

    Node start = {0, 0};
    Node end = {9, 9};

    aStar(start, end);

    return 0;
}