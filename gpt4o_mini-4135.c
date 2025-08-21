//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define GRID_SIZE 10
#define MAX_PLAYERS 5

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    Point goal;
    int g_cost; // Cost from start to this node
    int h_cost; // Heuristic cost to goal
    int f_cost; // Total cost
    struct Node* parent; // Pointer to parent node
} Node;

Node* openList[GRID_SIZE * GRID_SIZE];
Node* closedList[GRID_SIZE * GRID_SIZE];
int openCount = 0, closedCount = 0;

int grid[GRID_SIZE][GRID_SIZE] = {0}; // 0 = plain, 1 = wall

void initializeGrid() {
    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            grid[i][j] = 0; // Initialize grid with plain cells

    // Add some walls
    for (int i = 1; i < GRID_SIZE - 1; i++) {
        grid[i][5] = 1;
    }
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void addToOpenList(Node* node) {
    openList[openCount++] = node;
}

void addToClosedList(Node* node) {
    closedList[closedCount++] = node;
}

bool nodeExistsInClosedList(Point position) {
    for (int i = 0; i < closedCount; i++) {
        if (closedList[i]->position.x == position.x && closedList[i]->position.y == position.y) {
            return true;
        }
    }
    return false;
}

Node* getLowestFCostNode() {
    Node* bestNode = NULL;
    for (int i = 0; i < openCount; i++) {
        if (bestNode == NULL || openList[i]->f_cost < bestNode->f_cost) {
            bestNode = openList[i];
        }
    }
    return bestNode;
}

void removeNodeFromOpenList(Node* node) {
    for (int i = 0; i < openCount; i++) {
        if (openList[i] == node) {
            for (int j = i; j < openCount - 1; j++) {
                openList[j] = openList[j + 1];
            }
            openCount--;
            break;
        }
    }
}

void freeNode(Node* node) {
    free(node);
}

void aStarPathfinding(Point start, Point goal) {
    Node* startNode = malloc(sizeof(Node));
    startNode->position = start;
    startNode->g_cost = 0;
    startNode->h_cost = heuristic(start, goal);
    startNode->f_cost = startNode->g_cost + startNode->h_cost;
    startNode->parent = NULL;

    addToOpenList(startNode);

    while (openCount > 0) {
        Node* currentNode = getLowestFCostNode();
        if (currentNode->position.x == goal.x && currentNode->position.y == goal.y) {
            printf("Player reached the goal at (%d, %d)\n", currentNode->position.x, currentNode->position.y);
            while (currentNode != NULL) {
                printf("Path: (%d, %d)\n", currentNode->position.x, currentNode->position.y);
                currentNode = currentNode->parent;
            }
            return;
        }

        removeNodeFromOpenList(currentNode);
        addToClosedList(currentNode);

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx + dy) == 1) {  // Only consider horizontal and vertical moves
                    Point neighborPos = {currentNode->position.x + dx, currentNode->position.y + dy};
                    if (neighborPos.x < 0 || neighborPos.x >= GRID_SIZE || neighborPos.y < 0 || neighborPos.y >= GRID_SIZE || grid[neighborPos.x][neighborPos.y] == 1 || nodeExistsInClosedList(neighborPos)) {
                        continue;
                    }

                    Node* neighborNode = malloc(sizeof(Node));
                    neighborNode->position = neighborPos;
                    neighborNode->g_cost = currentNode->g_cost + 1;
                    neighborNode->h_cost = heuristic(neighborPos, goal);
                    neighborNode->f_cost = neighborNode->g_cost + neighborNode->h_cost;
                    neighborNode->parent = currentNode;

                    // If the neighbor is already in open list with a lower G cost, skip it
                    bool inOpen = false;
                    for (int i = 0; i < openCount; i++) {
                        if (openList[i]->position.x == neighborPos.x && openList[i]->position.y == neighborPos.y && openList[i]->g_cost <= neighborNode->g_cost) {
                            inOpen = true;
                            freeNode(neighborNode);
                            break;
                        }
                    }
                    if (!inOpen) {
                        addToOpenList(neighborNode);
                    }
                }
            }
        }
    }
    printf("No path found\n");
}

int main() {
    initializeGrid();
    
    Point playerGoals[MAX_PLAYERS] = {{8, 8}, {0, 0}, {0, 9}, {9, 0}, {9, 9}};
    
    for (int i = 0; i < MAX_PLAYERS; i++) {
        Point startPosition = {0, i}; // Different starting positions for players
        printf("Player %d starting at (%d, %d) aiming for (%d, %d)\n", i+1, startPosition.x, startPosition.y, playerGoals[i].x, playerGoals[i].y);
        aStarPathfinding(startPosition, playerGoals[i]);
        openCount = closedCount = 0; // Reset for next player
    }

    return 0;
}