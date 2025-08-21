//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE '#'
#define PATH '.'
#define START 'S'
#define END 'E'

typedef struct Node {
    int x;
    int y;
    int g;  // Cost from start to this node
    int h;  // Heuristic cost estimate to goal
    int f;  // Total cost
    struct Node* parent;
} Node;

typedef struct PriorityQueue {
    Node** nodes;
    int size;
    int capacity;
} PriorityQueue;

char grid[HEIGHT][WIDTH];
Node* openList[WIDTH * HEIGHT]; // List of nodes to be evaluated
Node* closedList[WIDTH * HEIGHT]; // List of nodes already evaluated
int openListCount = 0, closedListCount = 0;

void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    grid[2][3] = OBSTACLE;
    grid[2][4] = OBSTACLE;
    grid[2][5] = OBSTACLE;
    grid[5][3] = OBSTACLE;
    grid[6][3] = OBSTACLE;
    grid[7][3] = OBSTACLE;
    grid[8][3] = OBSTACLE;
    grid[0][0] = START;
    grid[9][9] = END;
}

int heuristic(Node* a, Node* b) {
    return abs(a->x - b->x) + abs(a->y - b->y);
}

void addToOpenList(Node* node) {
    openList[openListCount++] = node;
}

Node* popLowestCostNode() {
    int lowestIndex = 0;
    for (int i = 1; i < openListCount; i++) {
        if (openList[i]->f < openList[lowestIndex]->f) {
            lowestIndex = i;
        }
    }
    
    Node* lowest = openList[lowestIndex];
    openListCount--;
    openList[lowestIndex] = openList[openListCount];
    return lowest;
}

bool inClosedList(Node* node) {
    for (int i = 0; i < closedListCount; i++) {
        if (closedList[i]->x == node->x && closedList[i]->y == node->y) {
            return true;
        }
    }
    return false;
}

bool isWalkable(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] != OBSTACLE);
}

void reconstructPath(Node* current) {
    while (current) {
        if (grid[current->y][current->x] != START && grid[current->y][current->x] != END) {
            grid[current->y][current->x] = PATH;
        }
        current = current->parent;
    }
}

void aStar(int startX, int startY, int endX, int endY) {
    Node startNode = {startX, startY, 0, heuristic(&startNode, &(Node){endX, endY, 0, 0, 0, NULL}), 0, NULL};
    addToOpenList(&startNode);

    while (openListCount > 0) {
        Node* currentNode = popLowestCostNode();

        if (currentNode->x == endX && currentNode->y == endY) {
            reconstructPath(currentNode);
            return;
        }

        closedList[closedListCount++] = currentNode;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if ((dx == 0 && dy == 0) || (abs(dx) == abs(dy))) {
                    continue; // Ignore diagonals and self
                }

                int neighborX = currentNode->x + dx;
                int neighborY = currentNode->y + dy;

                if (!isWalkable(neighborX, neighborY) || inClosedList(&(Node){neighborX, neighborY, 0, 0, 0, NULL})) {
                    continue;
                }

                Node* neighborNode = malloc(sizeof(Node));
                neighborNode->x = neighborX;
                neighborNode->y = neighborY;
                neighborNode->g = currentNode->g + 1;
                neighborNode->h = heuristic(neighborNode, &(Node){endX, endY, 0, 0, 0, NULL});
                neighborNode->f = neighborNode->g + neighborNode->h;
                neighborNode->parent = currentNode;

                bool inOpenList = false;
                for (int i = 0; i < openListCount; i++) {
                    if (openList[i]->x == neighborNode->x && openList[i]->y == neighborNode->y) {
                        inOpenList = true;
                        if (neighborNode->g < openList[i]->g) {
                            openList[i] = neighborNode; // Update node
                        }
                        break;
                    }
                }

                if (!inOpenList) {
                    addToOpenList(neighborNode);
                }
            }
        }
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    initGrid();
    aStar(0, 0, 9, 9);
    printGrid();
    return 0;
}