//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define GRID_WIDTH 10
#define GRID_HEIGHT 10

#define OBSTACLE 'X'
#define EMPTY ' '
#define START 'S'
#define END 'E'
#define PATH '*'

typedef struct Node {
    int x, y;
    int gCost, hCost, fCost;
    struct Node* parent;
} Node;

Node* createNode(int x, int y, int g, int h, Node* parent) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->x = x;
    newNode->y = y;
    newNode->gCost = g;
    newNode->hCost = h;
    newNode->fCost = g + h;
    newNode->parent = parent;
    return newNode;
}

void freeNode(Node* node) {
    free(node);
}

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2); // Manhattan distance
}

bool isValid(int x, int y, char grid[GRID_HEIGHT][GRID_WIDTH]) {
    return (x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT && grid[y][x] != OBSTACLE);
}

void printGrid(char grid[GRID_HEIGHT][GRID_WIDTH]) {
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void backtrackPath(Node* node, char grid[GRID_HEIGHT][GRID_WIDTH]) {
    while (node != NULL) {
        if (grid[node->y][node->x] != 'S' && grid[node->y][node->x] != 'E') {
            grid[node->y][node->x] = PATH;
        }
        node = node->parent;
    }
}

bool aStar(char grid[GRID_HEIGHT][GRID_WIDTH], int startX, int startY, int endX, int endY) {
    Node* openList[GRID_WIDTH * GRID_HEIGHT];
    int openCount = 0;
    Node* closedList[GRID_WIDTH * GRID_HEIGHT];
    int closedCount = 0;
    
    Node* startNode = createNode(startX, startY, 0, heuristic(startX, startY, endX, endY), NULL);
    openList[openCount++] = startNode;

    while (openCount > 0) {
        Node* currentNode = openList[0];
        int currentIndex = 0;
        
        // Find the node with the lowest fCost
        for (int i = 1; i < openCount; i++) {
            if (openList[i]->fCost < currentNode->fCost) {
                currentNode = openList[i];
                currentIndex = i;
            }
        }

        // Move current node to closed list
        for (int i = currentIndex; i < openCount - 1; i++) {
            openList[i] = openList[i + 1];
        }
        openCount++;

        closedList[closedCount++] = currentNode;

        // Destination Reached
        if (currentNode->x == endX && currentNode->y == endY) {
            backtrackPath(currentNode, grid);
            return true;
        }

        // Explore neighbors
        int directions[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
        for (int i = 0; i < 4; i++) {
            int newX = currentNode->x + directions[i][0];
            int newY = currentNode->y + directions[i][1];

            if (!isValid(newX, newY, grid)) continue;

            int newGCost = currentNode->gCost + 1;
            Node* neighborNode = createNode(newX, newY, newGCost, heuristic(newX, newY, endX, endY), currentNode);
            
            // Check if neighbor is already in closed list
            bool inClosedList = false;
            for (int j = 0; j < closedCount; j++) {
                if (closedList[j]->x == neighborNode->x && closedList[j]->y == neighborNode->y) {
                    inClosedList = true;
                    freeNode(neighborNode);
                    break;
                }
            }
            if (inClosedList) continue;

            // Check if neighbor is already in open list and has a higher fCost
            bool inOpenList = false;
            for (int j = 0; j < openCount; j++) {
                if (openList[j]->x == neighborNode->x && openList[j]->y == neighborNode->y) {
                    inOpenList = true;
                    if (openList[j]->gCost > neighborNode->gCost) {
                        openList[j]->gCost = neighborNode->gCost;
                        openList[j]->fCost = neighborNode->fCost;
                        openList[j]->parent = neighborNode->parent;
                    }
                    freeNode(neighborNode);
                    break;
                }
            }
            if (!inOpenList) {
                openList[openCount++] = neighborNode;
            }
        }
    }

    // No path found
    return false;
}

int main() {
    char grid[GRID_HEIGHT][GRID_WIDTH] = {
        {EMPTY, EMPTY, EMPTY, EMPTY, OBSTACLE, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, OBSTACLE, EMPTY, OBSTACLE, OBSTACLE, EMPTY, OBSTACLE, OBSTACLE, EMPTY, EMPTY},
        {EMPTY, OBSTACLE, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, OBSTACLE, EMPTY, EMPTY},
        {EMPTY, EMPTY, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, EMPTY, OBSTACLE, EMPTY, EMPTY},
        {OBSTACLE, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, OBSTACLE, EMPTY, EMPTY},
        {EMPTY, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, OBSTACLE, OBSTACLE, OBSTACLE},
        {EMPTY, OBSTACLE, OBSTACLE, OBSTACLE, OBSTACLE, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, OBSTACLE, EMPTY, OBSTACLE, EMPTY, EMPTY},
        {OBSTACLE, OBSTACLE, OBSTACLE, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, OBSTACLE, END}
    };

    int startX = 0;
    int startY = 0;
    int endX = 9;
    int endY = 9;

    grid[startY][startX] = START;
    grid[endY][endX] = END;

    printf("Initial Grid:\n");
    printGrid(grid);

    if (aStar(grid, startX, startY, endX, endY)) {
        printf("Path found:\n");
        printGrid(grid);
    } else {
        printf("No path found!\n");
    }

    return 0;
}