//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NODES 100

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    float gCost; // cost from start to current node
    float hCost; // heuristic cost to target node
    float fCost; // total cost
    bool walkable;
    bool visited;
    struct Node* parent;
} Node;

Node grid[WIDTH][HEIGHT];
Node* openList[MAX_NODES];
int openListCount = 0;

float heuristic(Position a, Position b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

void addToOpenList(Node* node) {
    openList[openListCount++] = node;
}

void removeFromOpenList(Node* node) {
    for (int i = 0; i < openListCount; i++) {
        if (openList[i] == node) {
            openList[i] = openList[--openListCount];
            break;
        }
    }
}

Node* lowestFCostNode() {
    Node* lowest = NULL;
    for (int i = 0; i < openListCount; i++) {
        if (lowest == NULL || openList[i]->fCost < lowest->fCost) {
            lowest = openList[i];
        }
    }
    return lowest;
}

void reconstructPath(Node* targetNode) {
    Node* currentNode = targetNode;
    while (currentNode != NULL) {
        grid[currentNode->pos.x][currentNode->pos.y].visited = true; // Mark path
        currentNode = currentNode->parent;
    }
}

void printGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[x][y].visited) {
                printf("* "); // Path
            } else if (!grid[x][y].walkable) {
                printf("X "); // Impassable
            } else {
                printf("_ "); // Walkable
            }
        }
        printf("\n");
    }
}

void setupGrid() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y].pos.x = x;
            grid[x][y].pos.y = y;
            grid[x][y].walkable = (rand() % 10 != 0); // Randomly set walkable
            grid[x][y].visited = false;
            grid[x][y].parent = NULL;
            grid[x][y].gCost = grid[x][y].hCost = grid[x][y].fCost = 0.0;
        }
    }
    
    // Set impassable terrain
    for (int i = 0; i < 15; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        grid[x][y].walkable = false;
    }
}

bool aStar(Position start, Position target) {
    Node* startNode = &grid[start.x][start.y];
    Node* targetNode = &grid[target.x][target.y];
    
    addToOpenList(startNode);
    
    while (openListCount > 0) {
        Node* currentNode = lowestFCostNode();
        if (currentNode == targetNode) {
            reconstructPath(currentNode);
            return true;
        }
        
        removeFromOpenList(currentNode);
        currentNode->visited = true;
        
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) == abs(dy)) continue; // Prevent diagonal movement
                int newX = currentNode->pos.x + dx;
                int newY = currentNode->pos.y + dy;

                if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
                    Node* neighbor = &grid[newX][newY];
                    if (!neighbor->walkable || neighbor->visited) continue;

                    float tentativeGCost = currentNode->gCost + 1;

                    if (!neighbor->parent || tentativeGCost < neighbor->gCost) {
                        neighbor->parent = currentNode;
                        neighbor->gCost = tentativeGCost;
                        neighbor->hCost = heuristic(neighbor->pos, target);
                        neighbor->fCost = neighbor->gCost + neighbor->hCost;

                        if (!neighbor->parent) {
                            addToOpenList(neighbor);
                        }
                    }
                }
            }
        }
    }
    
    return false; // No path found
}

int main() {
    srand(time(NULL));
    setupGrid();

    Position start = {0, 0};
    Position target = {WIDTH - 1, HEIGHT - 1};

    if (aStar(start, target)) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    printGrid();
    return 0;
}