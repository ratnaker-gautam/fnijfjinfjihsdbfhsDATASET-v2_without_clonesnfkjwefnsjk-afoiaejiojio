//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLES 15

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int gCost; // Cost from start to current node
    int hCost; // Heuristic cost to target
    int fCost; // Total cost
    struct Node *parent;
} Node;

Node *openList[WIDTH * HEIGHT];
Node *closedList[WIDTH * HEIGHT];
int openCount = 0;
int closedCount = 0;
int grid[HEIGHT][WIDTH];

void initializeGrid() {
    memset(grid, 0, sizeof(grid));
    for (int i = 0; i < OBSTACLES; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        grid[y][x] = 1; // Mark as obstacle
    }
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

Node *createNode(Point pos, Node *parent) {
    Node *newNode = malloc(sizeof(Node));
    newNode->pos = pos;
    newNode->parent = parent;
    newNode->gCost = parent ? parent->gCost + 1 : 0; // Calculate gCost
    newNode->hCost = heuristic(pos, (Point){WIDTH - 1, HEIGHT - 1}); // Heuristic to goal
    newNode->fCost = newNode->gCost + newNode->hCost;
    return newNode;
}

void addNodeToOpen(Node *node) {
    openList[openCount++] = node;
}

void addNodeToClosed(Node *node) {
    closedList[closedCount++] = node;
}

bool isNodeInList(Node *node, Node **list, int count) {
    for (int i = 0; i < count; i++) {
        if (list[i]->pos.x == node->pos.x && list[i]->pos.y == node->pos.y) {
            return true;
        }
    }
    return false;
}

Node *getBestNode() {
    Node *bestNode = openList[0];
    for (int i = 1; i < openCount; i++) {
        if (openList[i]->fCost < bestNode->fCost ||
            (openList[i]->fCost == bestNode->fCost && openList[i]->hCost < bestNode->hCost)) {
            bestNode = openList[i];
        }
    }
    return bestNode;
}

void tracePath(Node *node) {
    printf("The path to the treasure is:\n");
    while (node != NULL) {
        printf("(%d, %d)\n", node->pos.x, node->pos.y);
        node = node->parent;
    }
}

void releaseNodes(Node **list, int count) {
    for (int i = 0; i < count; i++) {
        free(list[i]);
    }
}

void aStar(Point start) {
    addNodeToOpen(createNode(start, NULL));
    
    while (openCount > 0) {
        Node *currentNode = getBestNode();
        
        // Check if we reached the target
        if (currentNode->pos.x == WIDTH - 1 && currentNode->pos.y == HEIGHT - 1) {
            tracePath(currentNode);
            releaseNodes(openList, openCount);
            return;
        }

        // Move from open to closed
        for (int i = 0; i < openCount; i++) {
            if (openList[i] == currentNode) {
                openList[i] = openList[--openCount]; // Remove currentNode
                break;
            }
        }
        addNodeToClosed(currentNode);
        
        // Adding adjacent nodes
        Point moves[] = {{0,1}, {1,0}, {0,-1}, {-1,0}};
        for (int i = 0; i < 4; i++) {
            Point newPos = {currentNode->pos.x + moves[i].x, currentNode->pos.y + moves[i].y};
            if (newPos.x < 0 || newPos.x >= WIDTH || newPos.y < 0 || newPos.y >= HEIGHT || grid[newPos.y][newPos.x]) {
                continue; // Skip walls and out of bounds
            }
            if (isNodeInList(&newPos, closedList, closedCount)) {
                continue; // Skip if already evaluated
            }

            Node *neighbor = createNode(newPos, currentNode);
            if (!isNodeInList(neighbor, openList, openCount)) {
                addNodeToOpen(neighbor);
            } else {
                free(neighbor); // No need for redundant nodes
            }
        }
    }

    printf("No path found, my dear Watson!\n");
}

int main() {
    srand(time(NULL));
    initializeGrid();
    
    printf("Sherlock Holmes and Dr. Watson are on a quest to find the hidden treasure!\n");
    Point start = {0, 0};
    aStar(start);

    return 0;
}