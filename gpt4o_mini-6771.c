//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 20
#define HEIGHT 20
#define OBSTACLE 1
#define EMPTY 0
#define START 2
#define GOAL 3

int grid[HEIGHT][WIDTH];

typedef struct {
    int x;
    int y;
} Point;

typedef struct Node {
    Point position;
    struct Node *parent;
    double gCost; // Distance from start
    double hCost; // Heuristic cost to goal
    double fCost; // Total cost
} Node;

Node *createNode(int x, int y, Node *parent, double gCost, double hCost) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->position.x = x;
    newNode->position.y = y;
    newNode->parent = parent;
    newNode->gCost = gCost;
    newNode->hCost = hCost;
    newNode->fCost = gCost + hCost;
    return newNode;
}

double heuristic(Point a, Point b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y); // Manhattan distance
}

bool isValid(Point point) {
    return (point.x >= 0 && point.x < WIDTH && point.y >= 0 && point.y < HEIGHT && grid[point.y][point.x] != OBSTACLE);
}

void reconstructPath(Node *node) {
    if (node == NULL) return;
    
    reconstructPath(node->parent);
    printf("-> (%d, %d) ", node->position.x, node->position.y);
}

void aStar(Point start, Point goal) {
    Node **openList = (Node **)malloc(WIDTH * HEIGHT * sizeof(Node *));
    bool *closedList = (bool *)calloc(WIDTH * HEIGHT, sizeof(bool));
    int openListSize = 0;

    Node *startNode = createNode(start.x, start.y, NULL, 0.0, heuristic(start, goal));
    openList[openListSize++] = startNode;

    while (openListSize > 0) {
        // Find the node with the lowest fCost
        int lowestIndex = 0;
        for (int i = 1; i < openListSize; i++) {
            if (openList[i]->fCost < openList[lowestIndex]->fCost) {
                lowestIndex = i;
            }
        }

        Node *currentNode = openList[lowestIndex];

        // Check if we've reached the goal
        if (currentNode->position.x == goal.x && currentNode->position.y == goal.y) {
            printf("Path found: ");
            reconstructPath(currentNode);
            printf("\n");
            free(closedList);
            for (int i = 0; i < openListSize; i++) {
                free(openList[i]);
            }
            free(openList);
            return;
        }

        // Move current node to closed list
        closedList[currentNode->position.y * WIDTH + currentNode->position.x] = true;

        // Generate neighbors
        Point directions[4] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
        for (int i = 0; i < 4; i++) {
            Point neighborPos = {currentNode->position.x + directions[i].x, currentNode->position.y + directions[i].y};

            if (!isValid(neighborPos) || closedList[neighborPos.y * WIDTH + neighborPos.x]) continue;

            double tentativeGCost = currentNode->gCost + 1; // Assuming uniform cost

            bool inOpenList = false;
            for (int j = 0; j < openListSize; j++) {
                if (openList[j]->position.x == neighborPos.x && openList[j]->position.y == neighborPos.y) {
                    if (tentativeGCost >= openList[j]->gCost) inOpenList = true;
                    break;
                }
            }

            if (!inOpenList) {
                Node *neighborNode = createNode(neighborPos.x, neighborPos.y, currentNode, tentativeGCost, heuristic(neighborPos, goal));
                openList[openListSize++] = neighborNode;
            }
        }

        // Remove the current node from the open list
        openList[lowestIndex] = openList[--openListSize];
    }

    printf("No path found!\n");
    free(closedList);
    for (int i = 0; i < openListSize; i++) {
        free(openList[i]);
    }
    free(openList);
}

void initializeGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = EMPTY;
        }
    }
    // Adding some obstacles
    for (int i = 5; i < 15; i++) {
        grid[10][i] = OBSTACLE;
    }
    grid[0][0] = START;
    grid[HEIGHT-1][WIDTH-1] = GOAL;
}

int main() {
    initializeGrid();
    
    Point start = {0, 0};
    Point goal = {WIDTH - 1, HEIGHT - 1};

    printf("Starting A* Pathfinding from (%d, %d) to (%d, %d)\n", start.x, start.y, goal.x, goal.y);
    
    aStar(start, goal);

    return 0;
}