//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE '1'
#define OPEN '0'
#define START 'S'
#define GOAL 'G'
#define PATH 'P'

// Node structure
typedef struct Node {
    int x, y;
    float g;  // Cost from start to this node
    float h;  // Heuristic cost estimate to goal
    float f;  // Total cost
    struct Node* parent;
} Node;

// Grid representation
char grid[HEIGHT][WIDTH] = {
    {'S', '0', '0', '1', '0', '0', '1', '0', '0', '0'},
    {'0', '1', '0', '1', '0', '1', '1', '0', '1', '0'},
    {'0', '1', '0', '0', '0', '0', '0', '0', '1', '0'},
    {'0', '0', '0', '1', '1', '1', '0', '1', '1', '0'},
    {'0', '1', '0', '0', '0', '0', '0', '1', '0', '0'},
    {'0', '1', '1', '1', '1', '0', '1', '1', '1', '0'},
    {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
    {'0', '1', '1', '1', '1', '1', '1', '1', '1', '0'},
    {'0', '0', '0', '0', '0', '0', '0', '1', '0', '0'},
    {'0', '0', '1', '1', '1', '1', 'G', '1', '1', '1'},
};

// Heuristic function (Manhattan distance)
float heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Create a new node
Node* createNode(int x, int y, Node* parent) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->x = x;
    newNode->y = y;
    newNode->parent = parent;
    return newNode;
}

// Check if a position is within the grid and not an obstacle
bool isValid(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] != OBSTACLE);
}

// A* Pathfinding algorithm
void astar(int startX, int startY, int goalX, int goalY) {
    Node* openList[100]; // Simplified open list
    int openCount = 0;

    Node* startNode = createNode(startX, startY, NULL);
    startNode->g = 0;
    startNode->h = heuristic(startX, startY, goalX, goalY);
    startNode->f = startNode->g + startNode->h;

    openList[openCount++] = startNode;

    while (openCount > 0) {
        int currentIndex = -1;
        float lowestF = INFINITY;

        // Find the node with the lowest f in open list
        for (int i = 0; i < openCount; i++) {
            if (openList[i]->f < lowestF) {
                lowestF = openList[i]->f;
                currentIndex = i;
            }
        }

        Node* currentNode = openList[currentIndex];

        // Check if we've reached the goal
        if (currentNode->x == goalX && currentNode->y == goalY) {
            // Trace back the path
            while (currentNode) {
                grid[currentNode->y][currentNode->x] = PATH;
                currentNode = currentNode->parent;
            }
            break;
        }

        // Remove the current node from the open list
        for (int i = currentIndex; i < openCount - 1; i++) {
            openList[i] = openList[i + 1];
        }
        openCount--;

        // Explore neighbors (4 directions)
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if ((dx == 0) != (dy == 0)) { // Ensure it's one direction at a time
                    int neighborX = currentNode->x + dx;
                    int neighborY = currentNode->y + dy;

                    if (isValid(neighborX, neighborY)) {
                        Node* neighborNode = createNode(neighborX, neighborY, currentNode);
                        neighborNode->g = currentNode->g + 1;
                        neighborNode->h = heuristic(neighborX, neighborY, goalX, goalY);
                        neighborNode->f = neighborNode->g + neighborNode->h;

                        // Add neighbor to open list
                        openList[openCount++] = neighborNode;
                    }
                }
            }
        }
    }
}

// Main function
int main() {
    int startX = 0, startY = 0, goalX = 6, goalY = 9;
    printf("Pathfinding from S to G:\n");
    printf("Initial Map:\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", grid[y][x]);
        }
        printf("\n");
    }

    astar(startX, startY, goalX, goalY);
    
    printf("\nPath after A* Algorithm:\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", grid[y][x]);
        }
        printf("\n");
    }
    
    return 0;
}