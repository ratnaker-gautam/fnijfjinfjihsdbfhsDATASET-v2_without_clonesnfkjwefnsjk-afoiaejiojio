//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_PLAYERS 2
#define GRID_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    Point target;
    int id;
} Player;

typedef struct {
    Point point;
    float f_cost, g_cost, h_cost;
    struct Node *parent;
} Node;

Node *openSet[GRID_SIZE];
int openSetCount = 0;
bool closedSet[GRID_SIZE] = {false};
int grid[WIDTH][HEIGHT];

bool inBounds(Point p) {
    return p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT;
}

bool isObstacle(Point p) {
    return grid[p.x][p.y] == 1; // 1 indicates an obstacle
}

float heuristic(Point a, Point b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

void addToOpenSet(Node *node) {
    openSet[openSetCount++] = node;
}

void clearOpenSet() {
    openSetCount = 0;
}

Node* popLowestFCostNode() {
    if (openSetCount == 0) return NULL;
    Node *lowest = openSet[0];
    int lowestIndex = 0;

    for (int i = 1; i < openSetCount; i++) {
        if (openSet[i]->f_cost < lowest->f_cost) {
            lowest = openSet[i];
            lowestIndex = i;
        }
    }
    for (int i = lowestIndex; i < openSetCount - 1; i++) {
        openSet[i] = openSet[i + 1];
    }
    openSetCount--;
    return lowest;
}

void addNeighborNodes(Node *currentNode, Point target) {
    Point directions[4] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    
    for (int i = 0; i < 4; i++) {
        Point neighborPos = {currentNode->point.x + directions[i].x, currentNode->point.y + directions[i].y};

        if (!inBounds(neighborPos) || isObstacle(neighborPos) || closedSet[neighborPos.x + neighborPos.y * WIDTH]) {
            continue;
        }

        float newGCost = currentNode->g_cost + 1;
        float newHCost = heuristic(neighborPos, target);
        float newFCost = newGCost + newHCost;

        Node *neighborNode = malloc(sizeof(Node));
        neighborNode->point = neighborPos;
        neighborNode->g_cost = newGCost;
        neighborNode->h_cost = newHCost;
        neighborNode->f_cost = newFCost;
        neighborNode->parent = currentNode;

        addToOpenSet(neighborNode);
    }
}

void freeNodeList(Node *current) {
    while (current != NULL) {
        Node *temp = current;
        current = current->parent;
        free(temp);
    }
}

void aStar(Player *player) {
    clearOpenSet();
    Node *startNode = malloc(sizeof(Node));
    startNode->point = player->position;
    startNode->g_cost = 0;
    startNode->h_cost = heuristic(startNode->point, player->target);
    startNode->f_cost = startNode->h_cost;
    startNode->parent = NULL;

    addToOpenSet(startNode);

    while (openSetCount > 0) {
        Node *currentNode = popLowestFCostNode();
        if (currentNode->point.x == player->target.x && currentNode->point.y == player->target.y) {
            printf("Player %d reached the target at (%d, %d)\n", player->id, currentNode->point.x, currentNode->point.y);
            freeNodeList(currentNode);
            return;
        }

        closedSet[currentNode->point.x + currentNode->point.y * WIDTH] = true;
        addNeighborNodes(currentNode, player->target);
    }

    printf("Player %d could not find a path to the target\n", player->id);
    freeNodeList(NULL);
}

int main() {
    // Initialize grid and players
    for (int i = 0; i < WIDTH; i++)
        for (int j = 0; j < HEIGHT; j++)
            grid[i][j] = 0; // No obstacles

    // Set some obstacles
    grid[4][4] = 1;
    grid[4][5] = 1;
    grid[5][4] = 1;
    
    Player players[MAX_PLAYERS] = {
        {{0, 0}, {9, 9}, 1},
        {{0, 9}, {9, 0}, 2}
    };

    // Execute pathfinding for each player
    for (int i = 0; i < MAX_PLAYERS; i++) {
        memset(closedSet, false, sizeof(closedSet)); // Reset closed set for each player
        aStar(&players[i]);
    }

    return 0;
}