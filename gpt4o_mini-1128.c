//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE -1
#define EMPTY 0
#define START 1
#define GOAL 2

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node node;
    int gCost; // Cost from start to this node
    int hCost; // Heuristic cost from this node to goal
    int fCost; // Total cost
    Node* parent;
} PathNode;

int grid[HEIGHT][WIDTH];
PathNode* openList[WIDTH * HEIGHT];
PathNode* closedList[WIDTH * HEIGHT];
int openCount = 0;
int closedCount = 0;

void initializeGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = EMPTY;
        }
    }
}

void addObstacle(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        grid[y][x] = OBSTACLE;
    }
}

void printGrid(Node start, Node goal) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (start.x == x && start.y == y) {
                printf("S ");
            } else if (goal.x == x && goal.y == y) {
                printf("G ");
            } else if (grid[y][x] == OBSTACLE) {
                printf("# ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool isNodeInList(PathNode* nodeList[], int count, Node node) {
    for (int i = 0; i < count; i++) {
        if (nodeList[i]->node.x == node.x && nodeList[i]->node.y == node.y) {
            return true;
        }
    }
    return false;
}

PathNode* createPathNode(Node node, int gCost, Node* parent) {
    PathNode* newNode = (PathNode*)malloc(sizeof(PathNode));
    newNode->node = node;
    newNode->gCost = gCost;
    newNode->hCost = heuristic(node, (Node){WIDTH - 1, HEIGHT - 1});
    newNode->fCost = newNode->gCost + newNode->hCost;
    newNode->parent = parent;
    return newNode;
}

void addToOpenList(PathNode* node) {
    openList[openCount++] = node;
}

PathNode* popLowestFCost() {
    int index = 0;
    for (int i = 1; i < openCount; i++) {
        if (openList[i]->fCost < openList[index]->fCost) {
            index = i;
        }
    }
    PathNode* lowestNode = openList[index];
    for (int i = index; i < openCount - 1; i++) {
        openList[i] = openList[i + 1];
    }
    openCount--;
    return lowestNode;
}

void reconstructPath(PathNode* endNode) {
    PathNode* current = endNode;
    while (current != NULL) {
        grid[current->node.y][current->node.x] = START; // Mark path
        current = current->parent;
    }
}

void aStar(Node start, Node goal) {
    addToOpenList(createPathNode(start, 0, NULL));

    while (openCount > 0) {
        PathNode* currentNode = popLowestFCost();

        if (currentNode->node.x == goal.x && currentNode->node.y == goal.y) {
            reconstructPath(currentNode);
            return;
        }

        closedList[closedCount++] = currentNode;

        Node neighbors[] = {
            {currentNode->node.x + 1, currentNode->node.y},
            {currentNode->node.x - 1, currentNode->node.y},
            {currentNode->node.x, currentNode->node.y + 1},
            {currentNode->node.x, currentNode->node.y - 1},
        };

        for (int i = 0; i < 4; i++) {
            Node neighbor = neighbors[i];

            if (neighbor.x < 0 || neighbor.x >= WIDTH || neighbor.y < 0 || neighbor.y >= HEIGHT || grid[neighbor.y][neighbor.x] == OBSTACLE) {
                continue;
            }

            int gCost = currentNode->gCost + 1;

            if (isNodeInList(closedList, closedCount, neighbor)) {
                continue;
            }

            if (!isNodeInList(openList, openCount, neighbor)) {
                addToOpenList(createPathNode(neighbor, gCost, currentNode));
            } else {
                for (int j = 0; j < openCount; j++) {
                    if (openList[j]->node.x == neighbor.x && openList[j]->node.y == neighbor.y && openList[j]->gCost > gCost) {
                        openList[j]->gCost = gCost;
                        openList[j]->parent = currentNode;
                    }
                }
            }
        }
    }
}

int main() {
    Node start = {0, 0};
    Node goal = {9, 9};

    initializeGrid();
    addObstacle(1, 1);
    addObstacle(1, 2);
    addObstacle(1, 3);
    addObstacle(1, 4);
    addObstacle(2, 4);
    addObstacle(3, 4);
    addObstacle(4, 4);
    addObstacle(5, 4);
    addObstacle(6, 4);
    addObstacle(7, 4);
    addObstacle(8, 4);

    printf("Grid before executing A*:\n");
    printGrid(start, goal);

    aStar(start, goal);

    printf("\nGrid after executing A*:\n");
    printGrid(start, goal);

    // Free allocated memory
    for (int i = 0; i < openCount; i++) {
        free(openList[i]);
    }
    for (int i = 0; i < closedCount; i++) {
        free(closedList[i]);
    }

    return 0;
}