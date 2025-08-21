//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE '#'
#define EMPTY ' '
#define START 'S'
#define TARGET 'T'
#define PATH '*'

typedef struct Node {
    int x, y;
    int g_cost; // Cost from start node
    int h_cost; // Heuristic cost
    int f_cost; // g_cost + h_cost
    struct Node* parent;
} Node;

Node* createNode(int x, int y, int g, int h, Node* parent) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->x = x;
    node->y = y;
    node->g_cost = g;
    node->h_cost = h;
    node->f_cost = g + h;
    node->parent = parent;
    return node;
}

void freeNode(Node* node) {
    free(node);
}

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2); // Manhattan distance
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

bool isValid(int x, int y, char grid[HEIGHT][WIDTH]) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] != OBSTACLE);
}

void reconstructPath(Node* targetNode) {
    Node* current = targetNode;
    while (current != NULL) {
        printf("(%d, %d) ", current->x, current->y);
        current = current->parent;
    }
    printf("\n");
}

void aStar(char grid[HEIGHT][WIDTH], int startX, int startY, int targetX, int targetY) {
    Node* openList[WIDTH * HEIGHT] = { NULL };
    int openCount = 0;

    Node* startNode = createNode(startX, startY, 0, heuristic(startX, startY, targetX, targetY), NULL);
    openList[openCount++] = startNode;

    while (openCount > 0) {
        int lowestIndex = 0;
        for (int i = 1; i < openCount; i++) {
            if (openList[i]->f_cost < openList[lowestIndex]->f_cost) {
                lowestIndex = i;
            }
        }

        Node* currentNode = openList[lowestIndex];

        if (currentNode->x == targetX && currentNode->y == targetY) {
            printf("Path found: ");
            reconstructPath(currentNode);
            break;
        }

        for (int i = lowestIndex; i < openCount - 1; i++) {
            openList[i] = openList[i + 1];
        }
        openCount--;

        int directions[4][2] = { {0,1}, {1,0}, {0,-1}, {-1,0} }; // N, E, S, W
        for (int i = 0; i < 4; i++) {
            int newX = currentNode->x + directions[i][0];
            int newY = currentNode->y + directions[i][1];

            if (isValid(newX, newY, grid)) {
                int newG = currentNode->g_cost + 1;
                int newH = heuristic(newX, newY, targetX, targetY);
                Node* neighbor = createNode(newX, newY, newG, newH, currentNode);

                bool isInOpenList = false;
                for (int j = 0; j < openCount; j++) {
                    if (openList[j]->x == neighbor->x && openList[j]->y == neighbor->y) {
                        isInOpenList = true;
                        if (neighbor->g_cost < openList[j]->g_cost) {
                            openList[j]->g_cost = neighbor->g_cost;
                            openList[j]->f_cost = neighbor->f_cost;
                            openList[j]->parent = currentNode;
                        }
                        break;
                    }
                }
                if (!isInOpenList) {
                    openList[openCount++] = neighbor; // Add the neighbor to open list
                } else {
                    freeNode(neighbor); // Free the neighbor if it's already in open list
                }
            }
        }
        freeNode(currentNode); // Clean up
    }

    // Clean up remaining nodes in open list
    for (int i = 0; i < openCount; i++) {
        freeNode(openList[i]);
    }
}

int main() {
    char grid[HEIGHT][WIDTH] = {
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
        { ' ', '#', '#', '#', '#', ' ', '#', '#', '#', ' ' },
        { ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ' },
        { ' ', '#', '#', '#', ' ', '#', '#', ' ', '#', ' ' },
        { ' ', ' ', ' ', 'S', ' ', ' ', ' ', ' ', ' ', ' ' },
        { ' ', '#', '#', '#', '#', '#', '#', '#', ' ', ' ' },
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#', ' ', ' ' },
        { ' ', '#', '#', '#', '#', '#', '#', '#', ' ', ' ' },
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'T' },
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' }
    };

    int startX = 3, startY = 4; // Starting position of 'S'
    int targetX = 9, targetY = 8; // Target position of 'T'

    printf("Grid:\n");
    printGrid(grid);

    aStar(grid, startX, startY, targetX, targetY);

    return 0;
}