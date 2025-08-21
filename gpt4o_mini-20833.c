//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define GRID_SIZE 10
#define MAX_NODES 100

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int size;
} NodeList;

typedef struct {
    Node parent;
    float gCost;
    float hCost;
    float fCost;
    bool open;
    bool closed;
} NodeInfo;

Node grid[GRID_SIZE][GRID_SIZE];
NodeInfo nodeInfo[GRID_SIZE][GRID_SIZE];

const int directions[4][2] = {
    {0, 1},   // Right
    {1, 0},   // Down
    {0, -1},  // Left
    {-1, 0}   // Up
};

float heuristic(Node a, Node b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y); // Manhattan distance
}

void initNodeInfo() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            nodeInfo[i][j].gCost = INFINITY;
            nodeInfo[i][j].hCost = 0;
            nodeInfo[i][j].fCost = INFINITY;
            nodeInfo[i][j].open = false;
            nodeInfo[i][j].closed = false;
        }
    }
}

void addNode(NodeList *list, Node node) {
    if (list->size < MAX_NODES) {
        list->nodes[list->size++] = node;
    }
}

Node removeLowestFCostNode(NodeList *list) {
    int lowestIndex = 0;
    for (int i = 1; i < list->size; i++) {
        if (nodeInfo[list->nodes[i].x][list->nodes[i].y].fCost < nodeInfo[list->nodes[lowestIndex].x][list->nodes[lowestIndex].y].fCost) {
            lowestIndex = i;
        }
    }
    Node lowestNode = list->nodes[lowestIndex];
    list->nodes[lowestIndex] = list->nodes[list->size - 1];
    list->size--;
    return lowestNode;
}

bool isNodeValid(Node node) {
    return (node.x >= 0 && node.x < GRID_SIZE && node.y >= 0 && node.y < GRID_SIZE);
}

NodeList getNeighbors(Node node) {
    NodeList neighbors;
    neighbors.size = 0;

    for (int i = 0; i < 4; i++) {
        Node newNode = {node.x + directions[i][0], node.y + directions[i][1]};
        if (isNodeValid(newNode)) {
            addNode(&neighbors, newNode);
        }
    }
    return neighbors;
}

void aStarPathfinding(Node start, Node goal) {
    NodeList openList;
    openList.size = 0;

    initNodeInfo();
    nodeInfo[start.x][start.y].gCost = 0;
    nodeInfo[start.x][start.y].hCost = heuristic(start, goal);
    nodeInfo[start.x][start.y].fCost = nodeInfo[start.x][start.y].hCost;
    nodeInfo[start.x][start.y].parent = start;

    addNode(&openList, start);
    nodeInfo[start.x][start.y].open = true;

    while (openList.size > 0) {
        Node current = removeLowestFCostNode(&openList);
        nodeInfo[current.x][current.y].closed = true;

        if (current.x == goal.x && current.y == goal.y) {
            printf("Path Found!\n");
            Node node = goal;
            while (!(node.x == start.x && node.y == start.y)) {
                printf("(%d, %d) <- ", node.x, node.y);
                node = nodeInfo[node.x][node.y].parent;
            }
            printf("(%d, %d)\n", start.x, start.y);
            return;
        }

        NodeList neighbors = getNeighbors(current);
        for (int i = 0; i < neighbors.size; i++) {
            Node neighbor = neighbors.nodes[i];

            if (nodeInfo[neighbor.x][neighbor.y].closed) continue;

            float tentativeGCost = nodeInfo[current.x][current.y].gCost + 1; // cost of moving to neighbor is 1

            if (!nodeInfo[neighbor.x][neighbor.y].open || tentativeGCost < nodeInfo[neighbor.x][neighbor.y].gCost) {
                nodeInfo[neighbor.x][neighbor.y].gCost = tentativeGCost;
                nodeInfo[neighbor.x][neighbor.y].hCost = heuristic(neighbor, goal);
                nodeInfo[neighbor.x][neighbor.y].fCost = nodeInfo[neighbor.x][neighbor.y].gCost + nodeInfo[neighbor.x][neighbor.y].hCost;
                nodeInfo[neighbor.x][neighbor.y].parent = current;

                if (!nodeInfo[neighbor.x][neighbor.y].open) {
                    addNode(&openList, neighbor);
                    nodeInfo[neighbor.x][neighbor.y].open = true;
                }
            }
        }
    }

    printf("No Path Found!\n");
}

int main() {
    Node start = {0, 0}; // Starting point
    Node goal = {7, 7};  // Destination point

    printf("A* Pathfinding from (%d, %d) to (%d, %d)\n", start.x, start.y, goal.x, goal.y);
    aStarPathfinding(start, goal);

    return 0;
}