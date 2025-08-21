//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLES 15

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    float gCost;
    float hCost;
    float fCost;
    struct Node *parent;
} Node;

Node *openList[100];
Node *closedList[100];
int openListCount = 0;
int closedListCount = 0;
int grid[HEIGHT][WIDTH];

float heuristic(Point a, Point b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

void initializeGrid() {
    for(int i = 0; i < HEIGHT; i++)
        for(int j = 0; j < WIDTH; j++)
            grid[i][j] = 0;

    // Randomly place obstacles
    for(int i = 0; i < OBSTACLES; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (grid[y][x] != 1) {
            grid[y][x] = 1;  // 1 denotes an obstacle
        }
    }
}

void addToOpenList(Node *node) {
    openList[openListCount++] = node;
}

bool isInOpenList(Point position) {
    for(int i = 0; i < openListCount; i++) {
        if (openList[i]->position.x == position.x && openList[i]->position.y == position.y) {
            return true;
        }
    }
    return false;
}

bool isInClosedList(Point position) {
    for(int i = 0; i < closedListCount; i++) {
        if (closedList[i]->position.x == position.x && closedList[i]->position.y == position.y) {
            return true;
        }
    }
    return false;
}

Node* findLowestFCostNode() {
    Node *lowest = openList[0];
    for(int i = 1; i < openListCount; i++) {
        if (openList[i]->fCost < lowest->fCost) {
            lowest = openList[i];
        }
    }
    return lowest;
}

void reconstructPath(Node *node) {
    if (node->parent != NULL) {
        reconstructPath(node->parent);
    }
    printf("-> (%d, %d) ", node->position.x, node->position.y);
}

void aStar(Point start, Point goal) {
    Node *startNode = (Node *)malloc(sizeof(Node));
    startNode->position = start;
    startNode->gCost = 0;
    startNode->hCost = heuristic(start, goal);
    startNode->fCost = startNode->gCost + startNode->hCost;
    startNode->parent = NULL;

    addToOpenList(startNode);

    while (openListCount > 0) {
        Node *currentNode = findLowestFCostNode();
        if (currentNode->position.x == goal.x && currentNode->position.y == goal.y) {
            printf("A path to love has emerged:\n");
            reconstructPath(currentNode);
            printf("-> (Goal)\n");
            return;
        }

        for (int i = 0; i < closedListCount; i++) {
            if (closedList[i]->position.x == currentNode->position.x && closedList[i]->position.y == currentNode->position.y) {
                continue;
            }
        }

        closedList[closedListCount++] = currentNode;

        int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} }; // Adjacent squares
        for (int i = 0; i < 4; i++) {
            Point neighbor = { currentNode->position.x + directions[i][0], currentNode->position.y + directions[i][1] };

            if (neighbor.x < 0 || neighbor.x >= WIDTH || neighbor.y < 0 || neighbor.y >= HEIGHT || grid[neighbor.y][neighbor.x] == 1) {
                continue; // Skip obstacles and out of bounds
            }

            Node *neighborNode = (Node *)malloc(sizeof(Node));
            neighborNode->position = neighbor;
            neighborNode->gCost = currentNode->gCost + 1; // Assume each step costs 1
            neighborNode->hCost = heuristic(neighbor, goal);
            neighborNode->fCost = neighborNode->gCost + neighborNode->hCost;
            neighborNode->parent = currentNode;

            if (!isInOpenList(neighbor) && !isInClosedList(neighbor)) {
                addToOpenList(neighborNode);
            }
        }
    }

    printf("No path to love found…\n");
}

int main() {
    srand(time(0));
    initializeGrid();
    Point start = {0, 0};  // Knight's start position
    Point goal = {WIDTH - 1, HEIGHT - 1}; // True love's position

    printf("Grid with obstacles (1 represents obstacle):\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    aStar(start, goal);
    return 0;
}