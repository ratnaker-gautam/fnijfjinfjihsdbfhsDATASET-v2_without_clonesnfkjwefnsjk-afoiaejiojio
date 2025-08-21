//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define MAX_OBSTACLES 50
#define CELL_SIZE 5

typedef struct {
    int x, y;
} Point;

typedef struct Node {
    Point pos;
    int g, h, f;
    struct Node *parent;
} Node;

Node *openList[MAX_OBSTACLES];
Node *closedList[MAX_OBSTACLES];
int openListSize = 0, closedListSize = 0;

bool grid[WIDTH][HEIGHT];

void initializeGrid() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y] = true; // True means walkable
        }
    }
}

void placeObstacles() {
    srand(time(NULL));
    for (int i = 0; i < MAX_OBSTACLES; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (x != 0 || y != 0) {
            grid[x][y] = false; // False means obstacle
        }
    }
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

Node *createNode(int x, int y, Node *parent) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->pos.x = x;
    node->pos.y = y;
    node->g = parent ? parent->g + 1 : 0;
    node->h = heuristic((Point){x, y}, (Point){WIDTH - 1, HEIGHT - 1});
    node->f = node->g + node->h;
    node->parent = parent;
    return node;
}

bool isWalkable(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[x][y]);
}

bool isInOpenList(Node *node) {
    for (int i = 0; i < openListSize; i++) {
        if (openList[i]->pos.x == node->pos.x && openList[i]->pos.y == node->pos.y) {
            return true;
        }
    }
    return false;
}

bool isInClosedList(Node *node) {
    for (int i = 0; i < closedListSize; i++) {
        if (closedList[i]->pos.x == node->pos.x && closedList[i]->pos.y == node->pos.y) {
            return true;
        }
    }
    return false;
}

void addToOpenList(Node *node) {
    openList[openListSize++] = node;
}

void addToClosedList(Node *node) {
    closedList[closedListSize++] = node;
}

Node *getLowestFCostNode() {
    Node *lowest = NULL;
    for (int i = 0; i < openListSize; i++) {
        if (!lowest || openList[i]->f < lowest->f) {
            lowest = openList[i];
        }
    }
    return lowest;
}

void reconstructPath(Node *node) {
    printf("Path: \n");
    while (node) {
        printf("(%d, %d) ", node->pos.x, node->pos.y);
        node = node->parent;
    }
    printf("\n");
}

void aStarPathfinding() {
    Point start = {0, 0};
    Point goal = {WIDTH - 1, HEIGHT - 1};

    Node *startNode = createNode(start.x, start.y, NULL);
    addToOpenList(startNode);

    while (openListSize > 0) {
        Node *currentNode = getLowestFCostNode();
        
        if (currentNode->pos.x == goal.x && currentNode->pos.y == goal.y) {
            reconstructPath(currentNode);
            return;
        }

        addToClosedList(currentNode);
        
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) + abs(dy) != 1) continue; // Skip diagonal movement
                int newX = currentNode->pos.x + dx;
                int newY = currentNode->pos.y + dy;

                if (!isWalkable(newX, newY) || isInClosedList(createNode(newX, newY, currentNode))) {
                    continue;
                }

                Node *neighbor = createNode(newX, newY, currentNode);
                if (!isInOpenList(neighbor)) {
                    addToOpenList(neighbor);
                }
            }
        }
    }
    printf("No path found.\n");
}

int main() {
    initializeGrid();
    placeObstacles();
    aStarPathfinding();
    return 0;
}