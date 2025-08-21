//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_CELLS WIDTH * HEIGHT

typedef struct {
    int x, y;
} Coordinate;

typedef struct {
    Coordinate coord;
    int g, h, f;
    bool open;
    bool closed;
    struct Node *parent;
} Node;

Node grid[HEIGHT][WIDTH];

const int dx[4] = {0, 1, 0, -1};
const int dy[4] = {1, 0, -1, 0};

void initGrid() {
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            grid[j][i].coord.x = i;
            grid[j][i].coord.y = j;
            grid[j][i].g = INT_MAX;
            grid[j][i].h = 0;
            grid[j][i].f = INT_MAX;
            grid[j][i].open = false;
            grid[j][i].closed = false;
            grid[j][i].parent = NULL;
        }
    }
}

bool isValid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

int heuristic(Coordinate a, Coordinate b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void printPath(Node *node) {
    if (node == NULL) return;
    printPath(node->parent);
    printf("-> (%d, %d) ", node->coord.x, node->coord.y);
}

void aStar(Coordinate start, Coordinate goal) {
    Node *startNode = &grid[start.y][start.x];
    Node *goalNode = &grid[goal.y][goal.x];

    startNode->g = 0;
    startNode->h = heuristic(startNode->coord, goalNode->coord);
    startNode->f = startNode->g + startNode->h;
    startNode->open = true;

    Node *openList[MAX_CELLS];
    int openListSize = 0;

    openList[openListSize++] = startNode;

    while (openListSize > 0) {
        Node *currentNode = openList[0];
        for (int i = 1; i < openListSize; i++) {
            if (openList[i]->f < currentNode->f) {
                currentNode = openList[i];
            }
        }

        if (currentNode->coord.x == goalNode->coord.x && currentNode->coord.y == goalNode->coord.y) {
            printf("Path found: ");
            printPath(currentNode);
            printf("\n");
            return;
        }

        currentNode->open = false;
        currentNode->closed = true;

        for (int i = 0; i < 4; i++) {
            int neighborX = currentNode->coord.x + dx[i];
            int neighborY = currentNode->coord.y + dy[i];

            if (!isValid(neighborX, neighborY)) continue;

            Node *neighborNode = &grid[neighborY][neighborX];

            if (neighborNode->closed) continue;

            int tentativeG = currentNode->g + 1;

            if (!neighborNode->open || tentativeG < neighborNode->g) {
                neighborNode->g = tentativeG;
                neighborNode->h = heuristic(neighborNode->coord, goalNode->coord);
                neighborNode->f = neighborNode->g + neighborNode->h;
                neighborNode->parent = currentNode;

                if (!neighborNode->open) {
                    neighborNode->open = true;
                    openList[openListSize++] = neighborNode;
                }
            }
        }

        // Remove current node from open list
        for (int i = 0; i < openListSize; i++) {
            if (openList[i] == currentNode) {
                for (int j = i; j < openListSize - 1; j++) {
                    openList[j] = openList[j + 1];
                }
                openListSize--;
                break;
            }
        }
    }
    
    printf("No path found!\n");
}

int main() {
    initGrid();
    
    Coordinate start = {0, 0};
    Coordinate goal = {7, 5};

    printf("Starting A* Pathfinding from (%d, %d) to (%d, %d)\n", start.x, start.y, goal.x, goal.y);
    aStar(start, goal);

    return 0;
}