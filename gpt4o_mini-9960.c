//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define GRID_SIZE 10
#define OBSTACLE_CHAR '#'
#define PATH_CHAR '.'
#define START_CHAR 'S'
#define END_CHAR 'E'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int gCost; // Cost from start to current node
    int hCost; // Heuristic cost to end node
    int fCost; // Total cost
    struct Node* parent;
} Node;

Node* openList[GRID_SIZE * GRID_SIZE]; // Priority queue for open nodes
int openListCount = 0;

bool grid[GRID_SIZE][GRID_SIZE];
Point start, end;

void initializeGrid();
void printGrid();
int heuristic(Point a, Point b);
int addToOpenList(Node* node);
Node* findLowestFCost();
bool isInOpenList(Point p);
void reconstructPath(Node* node);
bool isWalkable(int x, int y);
void aStarSearch();

int main() {
    initializeGrid();
    aStarSearch();
    return 0;
}

void initializeGrid() {
    // Initialize the grid with walkable paths and some obstacles
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = true; // true means walkable
        }
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        grid[2][i] = false; // Adding an obstacle row
    }
    grid[0][0] = true; // Start point
    grid[GRID_SIZE-1][GRID_SIZE-1] = true; // End point

    start.x = 0; start.y = 0;
    end.x = GRID_SIZE - 1; end.y = GRID_SIZE - 1;
}

void printGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == start.x && j == start.y) {
                printf("%c ", START_CHAR);
            } else if (i == end.x && j == end.y) {
                printf("%c ", END_CHAR);
            } else if (!grid[i][j]) {
                printf("%c ", OBSTACLE_CHAR);
            } else {
                printf("%c ", EMPTY_CHAR);
            }
        }
        printf("\n");
    }
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int addToOpenList(Node* node) {
    openList[openListCount++] = node;
    return openListCount - 1;
}

Node* findLowestFCost() {
    Node* lowest = NULL;
    for (int i = 0; i < openListCount; i++) {
        if (lowest == NULL || openList[i]->fCost < lowest->fCost) {
            lowest = openList[i];
        }
    }
    return lowest;
}

bool isInOpenList(Point p) {
    for (int i = 0; i < openListCount; i++) {
        if (openList[i]->pos.x == p.x && openList[i]->pos.y == p.y) {
            return true;
        }
    }
    return false;
}

void reconstructPath(Node* node) {
    while (node->parent != NULL) {
        grid[node->pos.x][node->pos.y] = true; // Mark the path
        node = node->parent;
    }
    printGrid();
}

bool isWalkable(int x, int y) {
    return x >= 0 && y >= 0 && x < GRID_SIZE && y < GRID_SIZE && grid[x][y];
}

void aStarSearch() {
    Node* startNode = (Node*)malloc(sizeof(Node));
    startNode->pos = start;
    startNode->gCost = 0;
    startNode->hCost = heuristic(start, end);
    startNode->fCost = startNode->hCost;
    startNode->parent = NULL;

    addToOpenList(startNode);

    while (openListCount > 0) {
        Node* currentNode = findLowestFCost();
        if (currentNode->pos.x == end.x && currentNode->pos.y == end.y) {
            reconstructPath(currentNode);
            return;
        }

        // Remove currentNode from openList
        // (In a real implementation, you'd also have a closed list to manage explored nodes)

        static const Point directions[] = {
            {0, 1}, {1, 0}, {0, -1}, {-1, 0},
            {1, 1}, {-1, 1}, {1, -1}, {-1, -1}
        };

        for (int i = 0; i < sizeof(directions)/sizeof(Point); i++) {
            Point neighbor = {currentNode->pos.x + directions[i].x, currentNode->pos.y + directions[i].y};

            if (isWalkable(neighbor.x, neighbor.y)) {
                Node* neighborNode = (Node*)malloc(sizeof(Node));
                neighborNode->pos = neighbor;
                neighborNode->gCost = currentNode->gCost + 1;
                neighborNode->hCost = heuristic(neighbor, end);
                neighborNode->fCost = neighborNode->gCost + neighborNode->hCost;
                neighborNode->parent = currentNode;

                if (!isInOpenList(neighbor)) {
                    addToOpenList(neighborNode);
                }
            }
        }
    }

    printf("No path found!\n");
}