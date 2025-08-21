//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE '#'
#define PATH '.'
#define START 'S'
#define END 'E'

typedef struct {
    int x, y;
    int f, g, h;
    struct Node* parent;
} Node;

Node* createNode(int x, int y, int g, int h, Node* parent) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->x = x;
    node->y = y;
    node->g = g;
    node->h = h;
    node->f = g + h;
    node->parent = parent;
    return node;
}

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

bool isValidMove(int x, int y, char grid[HEIGHT][WIDTH]) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] != OBSTACLE);
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

void backtrackPath(Node* node, char grid[HEIGHT][WIDTH]) {
    while (node != NULL) {
        if (grid[node->y][node->x] == PATH) {
            grid[node->y][node->x] = '*'; // Mark path with '*'
        }
        node = node->parent;
    }
}

void aStar(char grid[HEIGHT][WIDTH], int startX, int startY, int endX, int endY) {
    Node* openList[WIDTH * HEIGHT];
    int openCount = 0;
    bool closed[HEIGHT][WIDTH] = {false};

    Node* startNode = createNode(startX, startY, 0, heuristic(startX, startY, endX, endY), NULL);
    openList[openCount++] = startNode;

    while (openCount > 0) {
        // Find node with the lowest f in the open list
        int lowestIndex = 0;
        for (int i = 1; i < openCount; i++) {
            if (openList[i]->f < openList[lowestIndex]->f) {
                lowestIndex = i;
            }
        }

        Node* currentNode = openList[lowestIndex];
        if (currentNode->x == endX && currentNode->y == endY) {
            backtrackPath(currentNode, grid);
            return;
        }

        // Move current node to closed list
        closed[currentNode->y][currentNode->x] = true;

        // Remove current node from open list
        for (int i = lowestIndex; i < openCount - 1; i++) {
            openList[i] = openList[i + 1];
        }
        openCount--;

        // Check neighbors
        int neighborOffsets[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        for (int i = 0; i < 4; i++) {
            int neighborX = currentNode->x + neighborOffsets[i][0];
            int neighborY = currentNode->y + neighborOffsets[i][1];

            if (isValidMove(neighborX, neighborY, grid) && !closed[neighborY][neighborX]) {
                int gCost = currentNode->g + 1;
                Node* neighborNode = createNode(neighborX, neighborY, gCost, heuristic(neighborX, neighborY, endX, endY), currentNode);

                // Check if neighbor node is already in open list
                bool inOpenList = false;
                for (int j = 0; j < openCount; j++) {
                    if (openList[j]->x == neighborNode->x && openList[j]->y == neighborNode->y) {
                        inOpenList = true;
                        // Check if this path to neighbor is better (lower g)
                        if (gCost < openList[j]->g) {
                            openList[j]->g = gCost;
                            openList[j]->f = gCost + openList[j]->h;
                            openList[j]->parent = currentNode;
                        }
                        break;
                    }
                }

                if (!inOpenList) {
                    openList[openCount++] = neighborNode;
                } else {
                    free(neighborNode);
                }
            }
        }
    }

    printf("No path found!\n");
}

int main() {
    char grid[HEIGHT][WIDTH] = {
        {'S', '.', '.', '#', '.', '.', '.', '#', '.', 'E', '.'},
        {'.', '#', '.', '#', '.', '#', '.', '#', '.', '.'},
        {'.', '#', '.', '.', '.', '.', '.', '#', '#', '.'},
        {'.', '.', '#', '#', '#', '.', '.', '.', '#', '.'},
        {'.', '#', '.', '#', '.', '#', '#', '.', '#', '.'},
        {'#', '#', '.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '#', '#', '#', '#', '#', '#', '.', '.'},
        {'.', '#', '.', '.', '.', '.', '#', '.', '#', '.'},
        {'.', '.', '#', '#', '#', '#', '.', '.', '#', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'}
    };

    printf("Grid:\n");
    printGrid(grid);
    
    int startX = 0, startY = 0;
    int endX = 8, endY = 0;

    printf("\nFinding path...\n");
    aStar(grid, startX, startY, endX, endY);
    
    printf("\nPath found:\n");
    printGrid(grid);

    return 0;
}