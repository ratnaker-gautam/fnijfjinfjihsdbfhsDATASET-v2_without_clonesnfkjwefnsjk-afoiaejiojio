//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE_COUNT 15

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node node;
    float gCost; // Cost from start to this node
    float hCost; // Heuristic cost to reach goal
    float fCost; // Total cost (gCost + hCost)
    Node* parent;
} AStarNode;

// Function Prototypes
void initializeGrid(int grid[WIDTH][HEIGHT]);
void displayGrid(int grid[WIDTH][HEIGHT], Node start, Node goal);
bool isValid(int grid[WIDTH][HEIGHT], int x, int y);
float heuristic(Node a, Node b);
AStarNode* createNode(int x, int y, float gCost, float hCost, AStarNode* parent);
void freeNodeList(AStarNode** nodeList, int count);
bool aStar(int grid[WIDTH][HEIGHT], Node start, Node goal);

int main() {
    int grid[WIDTH][HEIGHT]; 
    Node start = {0, 0}; 
    Node goal = {9, 9}; 

    initializeGrid(grid);
    grid[start.x][start.y] = 2; // Mark start
    grid[goal.x][goal.y] = 3;   // Mark goal

    if (aStar(grid, start, goal)) {
        printf("Path found!\n");
    } else {
        printf("No path exists.\n");
    }

    displayGrid(grid, start, goal);
    return 0;
}

// Initialize the grid with obstacles
void initializeGrid(int grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = 0; // Empty
        }
    }
    // Randomly place obstacles
    for (int i = 0; i < OBSTACLE_COUNT; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (grid[x][y] == 0) {
            grid[x][y] = 1; // Obstacle
        }
    }
}

// Display the grid with the path
void displayGrid(int grid[WIDTH][HEIGHT], Node start, Node goal) {
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            if (grid[i][j] == 0)
                printf(". ");
            else if (grid[i][j] == 1)
                printf("# ");
            else if (grid[i][j] == 2)
                printf("S ");
            else if (grid[i][j] == 3)
                printf("G ");
            else
                printf("* ");
        }
        printf("\n");
    }
}

// Check if the position is valid and not an obstacle
bool isValid(int grid[WIDTH][HEIGHT], int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[x][y] != 1);
}

// Calculate heuristic (Manhattan distance)
float heuristic(Node a, Node b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

// Create a new node for A*
AStarNode* createNode(int x, int y, float gCost, float hCost, AStarNode* parent) {
    AStarNode* node = (AStarNode*)malloc(sizeof(AStarNode));
    node->node.x = x;
    node->node.y = y;
    node->gCost = gCost;
    node->hCost = hCost;
    node->fCost = gCost + hCost;
    node->parent = parent;
    return node;
}

// Free the allocated node list
void freeNodeList(AStarNode** nodeList, int count) {
    for (int i = 0; i < count; i++) {
        free(nodeList[i]);
    }
    free(nodeList);
}

// A* pathfinding algorithm
bool aStar(int grid[WIDTH][HEIGHT], Node start, Node goal) {
    AStarNode** openList = (AStarNode**)malloc(sizeof(AStarNode*) * (WIDTH * HEIGHT));
    int openCount = 0;

    AStarNode* startNode = createNode(start.x, start.y, 0, heuristic(start, goal), NULL);
    openList[openCount++] = startNode;

    bool pathFound = false;

    while (openCount > 0) {
        // Find the node with the lowest fCost in openList
        int lowestIndex = 0;
        for (int i = 1; i < openCount; i++) {
            if (openList[i]->fCost < openList[lowestIndex]->fCost) {
                lowestIndex = i;
            }
        }
        AStarNode* currentNode = openList[lowestIndex];

        // Check if we reached the goal
        if (currentNode->node.x == goal.x && currentNode->node.y == goal.y) {
            pathFound = true;
            // Backtrack to mark the path
            AStarNode* pathNode = currentNode;
            while (pathNode != NULL) {
                grid[pathNode->node.x][pathNode->node.y] = 4; // Mark path
                pathNode = pathNode->parent;
            }
            break;
        }

        // Move current node from open to closed (not implemented for simplicity)
        openCount--;
        for (int i = lowestIndex; i < openCount; i++) {
            openList[i] = openList[i + 1];
        }

        // Generate neighbors (4 directions)
        Node directions[4] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
        for (int i = 0; i < 4; i++) {
            int newX = currentNode->node.x + directions[i].x;
            int newY = currentNode->node.y + directions[i].y;

            if (isValid(grid, newX, newY)) {
                float gCost = currentNode->gCost + 1; // Assume cost 1 for neighbor
                float hCost = heuristic((Node){newX, newY}, goal);
                
                // Check if this path to neighbor is better, if not skip
                bool skip = false;
                for (int j = 0; j < openCount; j++) {
                    if (openList[j]->node.x == newX && openList[j]->node.y == newY && openList[j]->gCost <= gCost) {
                        skip = true;
                        break;
                    }
                }

                if (!skip) {
                    AStarNode* neighborNode = createNode(newX, newY, gCost, hCost, currentNode);
                    openList[openCount++] = neighborNode;
                }
            }
        }
    }

    freeNodeList(openList, openCount);
    return pathFound;
}