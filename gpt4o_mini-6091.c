//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define GRID_WIDTH 10
#define GRID_HEIGHT 10

// Define the structure for a grid cell
typedef struct {
    int x, y;
    int g_cost; // Cost from start to current cell
    int h_cost; // Heuristic cost to goal
    int f_cost; // Total cost (g + h)
    bool walkable;
    bool closed;
    struct Node* parent;
} Node;

Node grid[GRID_WIDTH][GRID_HEIGHT];

// Function prototypes
void initializeGrid();
int heuristic(Node* a, Node* b);
void findPath(int startX, int startY, int endX, int endY);
void addNeighbors(Node* current);
Node* lowestFCostNode(Node** openSet, int openSetCount);
void printPath(Node* node);
bool isValid(int x, int y);
bool isWalkable(int x, int y);

// Main program
int main() {
    int startX = 0, startY = 0; // Starting coordinates
    int endX = 7, endY = 6;     // Ending coordinates

    initializeGrid();
    findPath(startX, startY, endX, endY);

    return 0;
}

// Function to initialize the grid
void initializeGrid() {
    for (int x = 0; x < GRID_WIDTH; x++) {
        for (int y = 0; y < GRID_HEIGHT; y++) {
            grid[x][y].x = x;
            grid[x][y].y = y;
            grid[x][y].g_cost = 0;
            grid[x][y].h_cost = 0;
            grid[x][y].f_cost = 0;
            grid[x][y].walkable = true;
            grid[x][y].closed = false;
            grid[x][y].parent = NULL;
        }
    }
  
    // Adding some obstacles
    grid[1][1].walkable = false;
    grid[1][2].walkable = false;
    grid[2][2].walkable = false;
    grid[4][4].walkable = false;
    grid[5][4].walkable = false;
    grid[6][4].walkable = false;
    grid[7][4].walkable = false;
    grid[8][4].walkable = false;
}

// Heuristic function to estimate distance
int heuristic(Node* a, Node* b) {
    return abs(a->x - b->x) + abs(a->y - b->y);
}

// Function to find the path using the A* algorithm
void findPath(int startX, int startY, int endX, int endY) {
    Node* startNode = &grid[startX][startY];
    Node* endNode = &grid[endX][endY];

    Node* openSet[GRID_WIDTH * GRID_HEIGHT];
    int openSetCount = 0;

    openSet[openSetCount++] = startNode;

    while (openSetCount > 0) {
        Node* currentNode = lowestFCostNode(openSet, openSetCount);
        
        // Check if goal is reached
        if (currentNode == endNode) {
            printPath(currentNode);
            return;
        }

        // Remove current from openSet
        openSetCount--;
        for (int i = 0; i < openSetCount; i++) {
            if (openSet[i] == currentNode) {
                openSet[i] = openSet[openSetCount];
                break;
            }
        }

        currentNode->closed = true;
        addNeighbors(currentNode);
    }

    printf("Path not found!\n");
}

// Function to add neighbors of the current node
void addNeighbors(Node* current) {
    int directions[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}}; // Up, Down, Left, Right

    for (int i = 0; i < 4; i++) {
        int newX = current->x + directions[i][0];
        int newY = current->y + directions[i][1];

        if (isValid(newX, newY) && isWalkable(newX, newY)) {
            Node* neighbor = &grid[newX][newY];

            if (neighbor->closed) continue;

            int tentative_g_cost = current->g_cost + 1;

            if (tentative_g_cost < neighbor->g_cost || neighbor->parent == NULL) {
                neighbor->parent = current;
                neighbor->g_cost = tentative_g_cost;
                neighbor->h_cost = heuristic(neighbor, &grid[7][6]); // Hardcoded target
                neighbor->f_cost = neighbor->g_cost + neighbor->h_cost;

                neighbor->closed = false;
            }
        }
    }
}

// Function to select the node with the lowest f cost
Node* lowestFCostNode(Node** openSet, int openSetCount) {
    Node* lowestNode = openSet[0];

    for (int i = 1; i < openSetCount; i++) {
        if (openSet[i]->f_cost < lowestNode->f_cost) {
            lowestNode = openSet[i];
        }
    }

    return lowestNode;
}

// Function to print the path found
void printPath(Node* node) {
    printf("Path to destination:\n");
    while (node != NULL) {
        printf("(%d, %d)\n", node->x, node->y);
        node = node->parent;
    }
}

// Function to check if a location is valid
bool isValid(int x, int y) {
    return (x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT);
}

// Function to check if a location is walkable
bool isWalkable(int x, int y) {
    return grid[x][y].walkable;
}