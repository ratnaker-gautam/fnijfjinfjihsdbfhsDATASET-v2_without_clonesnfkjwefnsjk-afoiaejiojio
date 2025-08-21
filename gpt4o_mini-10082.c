//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX 100

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node node;
    int g; // Cost from start to current node
    int h; // Heuristic cost to goal
    int f; // Total cost
} NodeData;

Node grid[WIDTH][HEIGHT];
bool visited[WIDTH][HEIGHT];
NodeData openList[MAX];
int openListCount = 0;

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void addOpenList(Node node, Node goal, int g) {
    if (openListCount < MAX) {
        openList[openListCount].node = node;
        openList[openListCount].g = g;
        openList[openListCount].h = heuristic(node, goal);
        openList[openListCount].f = openList[openListCount].g + openList[openListCount].h;
        openListCount++;
    }
}

NodeData getLowestF() {
    NodeData lowest = openList[0];
    int index = 0;

    for (int i = 1; i < openListCount; i++) {
        if (openList[i].f < lowest.f) {
            lowest = openList[i];
            index = i;
        }
    }

    openList[index] = openList[openListCount - 1];
    openListCount--;
    return lowest;
}

bool isValidNode(Node node) {
    return (node.x >= 0 && node.x < WIDTH && node.y >= 0 && node.y < HEIGHT && !visited[node.x][node.y]);
}

void aStar(Node start, Node goal) {
    addOpenList(start, goal, 0);
    
    while (openListCount > 0) {
        NodeData currentNodeData = getLowestF();
        Node currentNode = currentNodeData.node;

        if (currentNode.x == goal.x && currentNode.y == goal.y) {
            printf("Path found to goal (%d, %d)\n", goal.x, goal.y);
            return;
        }
        
        visited[currentNode.x][currentNode.y] = true;
        
        Node neighbors[4] = {
            {currentNode.x - 1, currentNode.y}, // Left
            {currentNode.x + 1, currentNode.y}, // Right
            {currentNode.x, currentNode.y - 1}, // Up
            {currentNode.x, currentNode.y + 1}  // Down
        };

        for (int i = 0; i < 4; i++) {
            if (isValidNode(neighbors[i])) {
                int g = currentNodeData.g + 1;
                addOpenList(neighbors[i], goal, g);
            }
        }
    }

    printf("No path found to goal (%d, %d)\n", goal.x, goal.y);
}

void initializeGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = (Node){i, j};
            visited[i][j] = false; // Mark all nodes as unvisited
        }
    }
}

void placeObstacles() {
    visited[4][4] = true; // Example obstacle
    visited[4][5] = true; // Example obstacle
    visited[4][6] = true; // Example obstacle
}

int main() {
    initializeGrid();
    placeObstacles();
    
    Node start = {0, 0};
    Node goal = {7, 7};
    
    aStar(start, goal);
    
    return 0;
}