//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define GRID_SIZE 10
#define INF 9999

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node position;
    double gCost; // Cost from start to current node
    double hCost; // Heuristic cost from current node to goal
    double fCost; // Total cost
    Node* parent; // Parent node
} NodeInfo;

NodeInfo grid[GRID_SIZE][GRID_SIZE];
bool closedList[GRID_SIZE][GRID_SIZE];
bool openList[GRID_SIZE][GRID_SIZE];

Node start = {0, 0};
Node goal = {9, 9};

double heuristic(Node a, Node b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

void initializeGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].position.x = i;
            grid[i][j].position.y = j;
            grid[i][j].gCost = INF;
            grid[i][j].hCost = INF;
            grid[i][j].fCost = INF;
            grid[i][j].parent = NULL;
            closedList[i][j] = false;
            openList[i][j] = false;
        }
    }
    grid[start.x][start.y].gCost = 0;
    grid[start.x][start.y].hCost = heuristic(start, goal);
    grid[start.x][start.y].fCost = grid[start.x][start.y].hCost;
}

bool isValid(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

void addToOpenList(NodeInfo neighbor) {
    if (!openList[neighbor.position.x][neighbor.position.y]) {
        openList[neighbor.position.x][neighbor.position.y] = true;
        grid[neighbor.position.x][neighbor.position.y] = neighbor;
    }
}

void aStarPathfinding() {
    NodeInfo currentNode, neighbor;

    while (true) {
        currentNode = (NodeInfo){.position = {-1, -1}, .fCost = INF};

        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (openList[i][j] && grid[i][j].fCost < currentNode.fCost) {
                    currentNode = grid[i][j];
                }
            }
        }

        if (currentNode.position.x == -1 && currentNode.position.y == -1) {
            printf("Path not found!\n");
            return;
        }

        openList[currentNode.position.x][currentNode.position.y] = false;
        closedList[currentNode.position.x][currentNode.position.y] = true;

        if (currentNode.position.x == goal.x && currentNode.position.y == goal.y) {
            printf("Path found:\n");
            Node* pathNode = &currentNode.position;
            while (pathNode != NULL) {
                printf("(%d, %d) ", pathNode->x, pathNode->y);
                pathNode = grid[pathNode->x][pathNode->y].parent;
            }
            printf("\n");
            return;
        }

        // Check neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) + abs(dy) != 1) continue; // Skip diagonals

                int newX = currentNode.position.x + dx;
                int newY = currentNode.position.y + dy;

                if (!isValid(newX, newY) || closedList[newX][newY]) continue;

                neighbor.position.x = newX;
                neighbor.position.y = newY;

                double gNew = currentNode.gCost + 1; // Assume cost to move is always 1
                if (gNew < grid[newX][newY].gCost || !openList[newX][newY]) {
                    grid[newX][newY].gCost = gNew;
                    grid[newX][newY].hCost = heuristic(neighbor.position, goal);
                    grid[newX][newY].fCost = grid[newX][newY].gCost + grid[newX][newY].hCost;
                    grid[newX][newY].parent = &currentNode.position;
                    addToOpenList(grid[newX][newY]);
                }
            }
        }
    }
}

int main() {
    initializeGrid();
    aStarPathfinding();
    return 0;
}