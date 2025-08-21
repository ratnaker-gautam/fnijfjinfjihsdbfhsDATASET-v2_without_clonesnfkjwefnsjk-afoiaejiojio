//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_PATH 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    float gCost;
    float hCost;
    float fCost;
    struct Node *parent;
} Node;

Node *openList[MAX_PATH];
Node *closedList[MAX_PATH];
int openListCount = 0, closedListCount = 0;

bool isInClosedList(Point pos) {
    for (int i = 0; i < closedListCount; i++) {
        if (closedList[i]->pos.x == pos.x && closedList[i]->pos.y == pos.y) {
            return true;
        }
    }
    return false;
}

bool isInOpenList(Point pos) {
    for (int i = 0; i < openListCount; i++) {
        if (openList[i]->pos.x == pos.x && openList[i]->pos.y == pos.y) {
            return true;
        }
    }
    return false;
}

float heuristic(Point a, Point b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

void pushOpenList(Node *node) {
    openList[openListCount++] = node;
}

Node *popLowestFCost() {
    int lowestIndex = 0;
    for (int i = 1; i < openListCount; i++) {
        if (openList[i]->fCost < openList[lowestIndex]->fCost) {
            lowestIndex = i;
        }
    }
    Node *lowestNode = openList[lowestIndex];
    openList[lowestIndex] = openList[--openListCount]; // remove the node
    return lowestNode;
}

void addAdjacentNodes(Node *currentNode, Point goal, Node grid[WIDTH][HEIGHT]) {
    Point directions[] = { {0, -1}, {1, 0}, {0, 1}, {-1, 0} };
    
    for (int i = 0; i < 4; i++) {
        Point newPos = { currentNode->pos.x + directions[i].x, currentNode->pos.y + directions[i].y };
        
        if (newPos.x < 0 || newPos.y < 0 || newPos.x >= WIDTH || newPos.y >= HEIGHT) {
            continue;
        }
        
        if (grid[newPos.x][newPos.y].parent) {
            continue; // Ignore if already visited
        }
        
        Node *newNode = malloc(sizeof(Node));
        newNode->pos = newPos;
        newNode->gCost = currentNode->gCost + 1;
        newNode->hCost = heuristic(newPos, goal);
        newNode->fCost = newNode->gCost + newNode->hCost;
        newNode->parent = currentNode;

        if (!isInOpenList(newPos)) {
            pushOpenList(newNode);
        } else if (newNode->gCost < grid[newPos.x][newPos.y].gCost) {
            grid[newPos.x][newPos.y] = *newNode; // Update to the better path
            free(newNode);
        } else {
            free(newNode);
        }
    }
}

void printPath(Node *node) {
    if (node == NULL) return;
    printPath(node->parent);
    printf(" -> (%d, %d)", node->pos.x, node->pos.y);
}

void aStar(Point start, Point goal, Node grid[WIDTH][HEIGHT]) {
    Node *startNode = malloc(sizeof(Node));
    startNode->pos = start;
    startNode->gCost = 0;
    startNode->hCost = heuristic(start, goal);
    startNode->fCost = startNode->hCost;
    startNode->parent = NULL;

    pushOpenList(startNode);
    
    while (openListCount > 0) {
        Node *currentNode = popLowestFCost();
        
        if (currentNode->pos.x == goal.x && currentNode->pos.y == goal.y) {
            printf("Path found:");
            printPath(currentNode);
            printf("\n");
            return;
        }

        closedList[closedListCount++] = currentNode;

        addAdjacentNodes(currentNode, goal, grid);
    }

    printf("No path found!\n");
}

int main() {
    Node grid[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].pos.x = i;
            grid[i][j].pos.y = j;
            grid[i][j].gCost = INFINITY;
            grid[i][j].hCost = 0;
            grid[i][j].fCost = 0;
            grid[i][j].parent = NULL;
        }
    }

    Point start = {0, 0};
    Point goal = {9, 9};

    aStar(start, goal, grid);

    // Free allocated memory in closed list
    for (int i = 0; i < closedListCount; i++) {
        free(closedList[i]);
    }
    
    return 0;
}