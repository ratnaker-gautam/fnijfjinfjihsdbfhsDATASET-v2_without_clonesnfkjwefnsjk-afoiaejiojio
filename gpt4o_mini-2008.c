//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define GRID_SIZE 10
#define INF 99999

typedef struct Node {
    int x, y;
    int gCost;    // Cost from start to this node
    int hCost;    // Heuristic cost to the end node
    int fCost;    // Total cost
    struct Node* parent;
} Node;

Node* openList[GRID_SIZE * GRID_SIZE];
Node* closedList[GRID_SIZE * GRID_SIZE];
int openListCount = 0;
int closedListCount = 0;
char grid[GRID_SIZE][GRID_SIZE] = {
    {'.', '.', '.', '#', '.', '.', '.', '.', '.', '.'},
    {'.', '#', '.', '#', '.', '#', '#', '#', '#', '.'},
    {'.', '#', '.', '.', '.', '.', '#', '.', '#', '.'},
    {'.', '#', '#', '#', '#', '.', '#', '.', '#', '.'},
    {'.', '.', '.', '#', '.', '.', '.', '.', '.', '.'},
    {'.', '#', '.', '#', '#', '#', '#', '#', '#', '.'},
    {'.', '#', '.', '.', '.', '.', '.', '#', '.', '.'},
    {'.', '#', '#', '#', '#', '#', '.', '#', '#', '.'},
    {'.', '.', '.', '.', '#', '.', '.', '.', 'E', '.'},
    {'S', '#', '#', '#', '#', '#', '#', '#', '#', '.'}
};

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2); // Manhattan distance
}

bool isNodeInList(Node* list[], int count, int x, int y) {
    for (int i = 0; i < count; i++) {
        if (list[i]->x == x && list[i]->y == y) {
            return true;
        }
    }
    return false;
}

Node* createNode(int x, int y, Node* parent) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->x = x;
    node->y = y;
    node->gCost = parent ? parent->gCost + 1 : 0;
    node->hCost = heuristic(x, y, GRID_SIZE - 1, 0);
    node->fCost = node->gCost + node->hCost;
    node->parent = parent;
    return node;
}

void addOpenList(Node* node) {
    openList[openListCount++] = node;
}

Node* popLowestFCost() {
    int lowestIndex = 0;
    for (int i = 1; i < openListCount; i++) {
        if (openList[i]->fCost < openList[lowestIndex]->fCost) {
            lowestIndex = i;
        }
    }
    Node* node = openList[lowestIndex];
    openList[lowestIndex] = openList[--openListCount];
    return node;
}

void reconstructPath(Node* node) {
    while (node) {
        grid[node->x][node->y] = '*'; // Mark the path
        node = node->parent;
    }
}

bool moveNode(int x, int y, Node* parent) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE || grid[x][y] == '#') {
        return false; // Out of bounds or obstacle
    }
    
    if (isNodeInList(closedList, closedListCount, x, y)) {
        return false; // Already evaluated
    }

    Node* newNode = createNode(x, y, parent);
    
    if (!isNodeInList(openList, openListCount, x, y)) {
        addOpenList(newNode);
    } else {
        for (int i = 0; i < openListCount; i++) {
            if (openList[i]->x == x && openList[i]->y == y) {
                if (newNode->gCost < openList[i]->gCost) {
                    openList[i]->gCost = newNode->gCost;
                    openList[i]->parent = parent;
                }
                free(newNode);
                break;
            }
        }
    }
    return true;
}

void aStar() {
    Node* startNode = createNode(9, 0, NULL); // Start position
    Node* endNode = NULL;

    addOpenList(startNode);

    while (openListCount > 0) {
        Node* currentNode = popLowestFCost();
        closedList[closedListCount++] = currentNode;

        if (currentNode->x == 0 && currentNode->y == GRID_SIZE - 1) {
            endNode = currentNode;
            break;
        }

        // Move to adjacent nodes
        moveNode(currentNode->x - 1, currentNode->y, currentNode); // Up
        moveNode(currentNode->x + 1, currentNode->y, currentNode); // Down
        moveNode(currentNode->x, currentNode->y - 1, currentNode); // Left
        moveNode(currentNode->x, currentNode->y + 1, currentNode); // Right
    }

    if (endNode) {
        reconstructPath(endNode);
    }
}

void printGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    printf("Welcome to the A* Pathfinding Algorithm!\n");
    printf("Here is the grid with 'S' as start, 'E' as end, and '#' as obstacles:\n");
    
    printGrid();
    aStar();
    
    printf("\nThe path found from 'S' to 'E' is:\n");
    printGrid();
    
    return 0;
}