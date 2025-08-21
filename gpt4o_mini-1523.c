//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NODES 100

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int count;
} OpenSet;

typedef struct {
    Node parent;
    int gCost;
    int fCost;
} NodeInfo;

OpenSet openSet;
NodeInfo nodeInfo[WIDTH][HEIGHT];
bool closedSet[WIDTH][HEIGHT];

void init() {
    openSet.count = 0;
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            nodeInfo[i][j].gCost = 0;
            nodeInfo[i][j].fCost = 0;
            closedSet[i][j] = false;
        }
    }
}

void addOpenSet(Node n) {
    openSet.nodes[openSet.count++] = n;
}

bool isOpenSetEmpty() {
    return openSet.count == 0;
}

Node getLowestFCostNode() {
    int lowestIndex = 0;
    for (int i = 1; i < openSet.count; i++) {
        if (nodeInfo[openSet.nodes[i].x][openSet.nodes[i].y].fCost < nodeInfo[openSet.nodes[lowestIndex].x][openSet.nodes[lowestIndex].y].fCost) {
            lowestIndex = i;
        }
    }
    Node lowestNode = openSet.nodes[lowestIndex];
    openSet.nodes[lowestIndex] = openSet.nodes[--openSet.count]; // Remove and return the lowest node.
    return lowestNode;
}

bool isGoal(Node current, Node goal) {
    return (current.x == goal.x && current.y == goal.y);
}

int manhattanDistance(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void reconstructPath(Node start, Node goal) {
    Node current = goal;
    printf("Path from (%d, %d) to (%d, %d):\n", start.x, start.y, goal.x, goal.y);
    while (current.x != start.x || current.y != start.y) {
        printf("(%d, %d) ", current.x, current.y);
        current = nodeInfo[current.x][current.y].parent;
    }
    printf("(%d, %d)\n", start.x, start.y);
}

void processNeighbors(Node current, Node goal) {
    int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };
  
    for (int i = 0; i < 4; i++) {
        Node neighbor = { current.x + directions[i][0], current.y + directions[i][1] };
        
        if (neighbor.x < 0 || neighbor.x >= WIDTH || neighbor.y < 0 || neighbor.y >= HEIGHT) continue;
        if (closedSet[neighbor.x][neighbor.y]) continue;

        int tentativeGCost = nodeInfo[current.x][current.y].gCost + 1;

        if (tentativeGCost < nodeInfo[neighbor.x][neighbor.y].gCost || nodeInfo[neighbor.x][neighbor.y].gCost == 0) {
            nodeInfo[neighbor.x][neighbor.y].gCost = tentativeGCost;
            nodeInfo[neighbor.x][neighbor.y].fCost = tentativeGCost + manhattanDistance(neighbor, goal);
            nodeInfo[neighbor.x][neighbor.y].parent = current;

            bool found = false;
            for (int j = 0; j < openSet.count; j++) {
                if (openSet.nodes[j].x == neighbor.x && openSet.nodes[j].y == neighbor.y) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                addOpenSet(neighbor);
            }
        }
    }
}

void aStar(Node start, Node goal) {
    addOpenSet(start);
    nodeInfo[start.x][start.y].gCost = 0;
    nodeInfo[start.x][start.y].fCost = manhattanDistance(start, goal);
    
    while (!isOpenSetEmpty()) {
        Node current = getLowestFCostNode();

        if (isGoal(current, goal)) {
            reconstructPath(start, goal);
            return;
        }

        closedSet[current.x][current.y] = true;
        processNeighbors(current, goal);
    }
    printf("No path found from (%d, %d) to (%d, %d).\n", start.x, start.y, goal.x, goal.y);
}

int main() {
    init();
    
    Node start = {0, 0};
    Node goal = {7, 5};
    
    aStar(start, goal);
    
    return 0;
}