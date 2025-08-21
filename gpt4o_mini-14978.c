//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10

#define OPEN 0
#define BLOCKED 1
#define START 2
#define GOAL 3
#define PATH 4

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point point;
    int g; // Cost from start to current node
    int h; // Heuristic cost to goal
    int f; // Total cost
    struct Node* parent;
} Node;

int grid[HEIGHT][WIDTH] = {
    {0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
    {0, 1, 0, 1, 0, 1, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 1, 1, 1, 1, 0},
    {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 3},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 1, 1, 1, 1, 1, 0, 1, 0, 0},
    {2, 0, 0, 0, 0, 0, 0, 0, 1, 0},
};

Node* createNode(Point point, Node* parent) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->point = point;
    newNode->g = parent ? parent->g + 1 : 0;
    newNode->h = 0;
    newNode->f = 0;
    newNode->parent = parent;
    return newNode;
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool isValidPoint(Point p) {
    return (p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT && grid[p.y][p.x] != BLOCKED);
}

Node** openList;
int openListSize = 0;

void addToOpenList(Node* node) {
    openList[openListSize++] = node;
}

Node* popLowestFNode() {
    int lowestIndex = 0;
    for (int i = 1; i < openListSize; i++) {
        if (openList[i]->f < openList[lowestIndex]->f) {
            lowestIndex = i;
        }
    }
    Node* lowestNode = openList[lowestIndex];
    openList[lowestIndex] = openList[--openListSize];
    return lowestNode;
}

bool inOpenList(Node* node) {
    for (int i = 0; i < openListSize; i++) {
        if (openList[i]->point.x == node->point.x && openList[i]->point.y == node->point.y) {
            return true;
        }
    }
    return false;
}

bool aStar(Point start, Point goal) {
    openList = (Node**) malloc(WIDTH * HEIGHT * sizeof(Node*));
    
    Node* startNode = createNode(start, NULL);
    startNode->h = heuristic(start, goal);
    startNode->f = startNode->g + startNode->h;

    addToOpenList(startNode);

    while (openListSize > 0) {
        Node* currentNode = popLowestFNode();

        if (currentNode->point.x == goal.x && currentNode->point.y == goal.y) {
            // Reached the goal
            Node* backtrack = currentNode;
            while (backtrack != NULL) {
                grid[backtrack->point.y][backtrack->point.x] = PATH;
                backtrack = backtrack->parent;
            }
            free(openList);
            return true;
        }

        Point neighbors[4] = {
            {currentNode->point.x, currentNode->point.y - 1},
            {currentNode->point.x + 1, currentNode->point.y},
            {currentNode->point.x, currentNode->point.y + 1},
            {currentNode->point.x - 1, currentNode->point.y},
        };

        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];
            if (isValidPoint(neighbor)) {
                Node* neighborNode = createNode(neighbor, currentNode);
                neighborNode->h = heuristic(neighbor, goal);
                neighborNode->f = neighborNode->g + neighborNode->h;

                if (!inOpenList(neighborNode)) {
                    addToOpenList(neighborNode);
                } else {
                    free(neighborNode);
                }
            }
        }
        free(currentNode);
    }

    free(openList);
    return false; // No path found
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == BLOCKED) {
                printf("█ ");
            } else if (grid[i][j] == PATH) {
                printf(". ");
            } else if (grid[i][j] == START) {
                printf("S ");
            } else if (grid[i][j] == GOAL) {
                printf("G ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    Point start = {1, 9}; // Start coordinates
    Point goal = {9, 5};  // Goal coordinates

    printf("Initial grid:\n");
    printGrid();

    if (aStar(start, goal)) {
        printf("\nPath found:\n");
    } else {
        printf("\nNo path found.\n");
    }

    printGrid();

    return 0;
}