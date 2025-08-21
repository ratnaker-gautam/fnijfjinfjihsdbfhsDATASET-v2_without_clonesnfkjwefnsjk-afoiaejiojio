//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE '#'
#define FREE '.'
#define START 'S'
#define END 'E'

typedef struct Node {
    int x, y;
    double g, h, f;
    struct Node* parent;
} Node;

Node* openList[WIDTH * HEIGHT];
int openListSize = 0;
char grid[HEIGHT][WIDTH] = {
    {'.', '.', '.', '.', '#', '.', '.', 'E', '.', '.'},
    {'.', '#', '#', '.', '#', '.', '#', '#', '#', '.'},
    {'.', '#', '.', '.', '.', '.', '.', '.', '#', '.'},
    {'S', '#', '#', '#', '#', '#', '#', '.', '#', '.'},
    {'.', '.', '.', '.', '#', '.', '.', '.', '#', '.'},
    {'.', '#', '#', '#', '#', '#', '#', '.', '#', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '.'},
    {'.', '.', '.', '.', '#', '.', '.', '.', '#', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'}
};

double heuristic(int x1, int y1, int x2, int y2) {
    return fabs(x1 - x2) + fabs(y1 - y2);
}

Node* createNode(int x, int y, double g, double h) {
    Node* node = (Node*) malloc(sizeof(Node));
    node->x = x;
    node->y = y;
    node->g = g;
    node->h = h;
    node->f = g + h;
    node->parent = NULL;
    return node;
}

void addToOpenList(Node* node) {
    openList[openListSize++] = node;
}

void removeFromOpenList(Node* node) {
    for (int i = 0; i < openListSize; i++) {
        if (openList[i] == node) {
            openList[i] = openList[--openListSize];
            return;
        }
    }
}

bool isInOpenList(int x, int y) {
    for (int i = 0; i < openListSize; i++) {
        if (openList[i]->x == x && openList[i]->y == y) {
            return true;
        }
    }
    return false;
}

bool isValid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] != OBSTACLE;
}

void tracePath(Node* node) {
    while (node) {
        if (grid[node->y][node->x] == 'E') {
            grid[node->y][node->x] = '*';
        } else if (grid[node->y][node->x] != 'S') {
            grid[node->y][node->x] = '*';
        }
        node = node->parent;
    }
}

void freeNodeList() {
    for (int i = 0; i < openListSize; i++) {
        free(openList[i]);
    }
}

void aStar(int startX, int startY, int endX, int endY) {
    Node* startNode = createNode(startX, startY, 0, heuristic(startX, startY, endX, endY));
    addToOpenList(startNode);

    while (openListSize > 0) {
        Node* currentNode = openList[0];
        for (int i = 1; i < openListSize; i++) {
            if (openList[i]->f < currentNode->f) {
                currentNode = openList[i];
            }
        }

        removeFromOpenList(currentNode);

        if (currentNode->x == endX && currentNode->y == endY) {
            tracePath(currentNode);
            freeNodeList();
            return;
        }

        int directions[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
        
        for (int i = 0; i < 4; i++) {
            int newX = currentNode->x + directions[i][0];
            int newY = currentNode->y + directions[i][1];

            if (isValid(newX, newY)) {
                double newG = currentNode->g + 1;
                double newH = heuristic(newX, newY, endX, endY);
                if (!isInOpenList(newX, newY) || newG < currentNode->g) {
                    Node* neighbor = createNode(newX, newY, newG, newH);
                    neighbor->parent = currentNode;
                    addToOpenList(neighbor);
                }
            }
        }
    }
    printf("No path found!\n");
}

void printGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    printf("Grid with Start (S) and End (E):\n");
    printGrid();
    aStar(0, 3, 7, 0);
    printf("\nPath found:\n");
    printGrid();
    return 0;
}