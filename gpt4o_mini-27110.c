//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: protected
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
} NodeList;

typedef struct {
    Node parent;
    int g_cost;
    int h_cost;
    int f_cost;
    bool open;
    bool closed;
} NodeInfo;

NodeInfo grid[WIDTH][HEIGHT];

int calculateH(Node start, Node end) {
    return abs(start.x - end.x) + abs(start.y - end.y);
}

NodeList getNeighbors(Node node) {
    NodeList neighbors;
    neighbors.count = 0;

    int directions[4][2] = {
        {0, 1},  // Up
        {1, 0},  // Right
        {0, -1}, // Down
        {-1, 0}  // Left
    };

    for (int i = 0; i < 4; i++) {
        int newX = node.x + directions[i][0];
        int newY = node.y + directions[i][1];

        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
            neighbors.nodes[neighbors.count++] = (Node){newX, newY};
        }
    }
    return neighbors;
}

Node findLowestFCostNode(NodeList *openList) {
    Node lowestNode = openList->nodes[0];
    int lowestCost = grid[lowestNode.x][lowestNode.y].f_cost;

    for (int i = 1; i < openList->count; i++) {
        Node currentNode = openList->nodes[i];
        if (grid[currentNode.x][currentNode.y].f_cost < lowestCost) {
            lowestCost = grid[currentNode.x][currentNode.y].f_cost;
            lowestNode = currentNode;
        }
    }
    return lowestNode;
}

void reconstructPath(Node start, Node end) {
    Node current = end;
    while (current.x != start.x || current.y != start.y) {
        printf("Path: (%d, %d)\n", current.x, current.y);
        current = grid[current.x][current.y].parent;
    }
    printf("Path: (%d, %d)\n", start.x, start.y);
}

void aStar(Node start, Node end) {
    NodeList openList;
    openList.count = 0;

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y].g_cost = INFINITY;
            grid[x][y].h_cost = INFINITY;
            grid[x][y].f_cost = INFINITY;
            grid[x][y].open = false;
            grid[x][y].closed = false;
        }
    }

    grid[start.x][start.y].g_cost = 0;
    grid[start.x][start.y].h_cost = calculateH(start, end);
    grid[start.x][start.y].f_cost = grid[start.x][start.y].h_cost;

    openList.nodes[openList.count++] = start;
    grid[start.x][start.y].open = true;

    while (openList.count > 0) {
        Node currentNode = findLowestFCostNode(&openList);

        if (currentNode.x == end.x && currentNode.y == end.y) {
            reconstructPath(start, currentNode);
            return;
        }

        grid[currentNode.x][currentNode.y].open = false;
        grid[currentNode.x][currentNode.y].closed = true;

        NodeList neighbors = getNeighbors(currentNode);

        for (int i = 0; i < neighbors.count; i++) {
            Node neighbor = neighbors.nodes[i];
            if (grid[neighbor.x][neighbor.y].closed) continue;

            int tentativeGCost = grid[currentNode.x][currentNode.y].g_cost + 1;

            if (!grid[neighbor.x][neighbor.y].open || tentativeGCost < grid[neighbor.x][neighbor.y].g_cost) {
                grid[neighbor.x][neighbor.y].parent = currentNode;
                grid[neighbor.x][neighbor.y].g_cost = tentativeGCost;
                grid[neighbor.x][neighbor.y].h_cost = calculateH(neighbor, end);
                grid[neighbor.x][neighbor.y].f_cost = grid[neighbor.x][neighbor.y].g_cost + grid[neighbor.x][neighbor.y].h_cost;

                if (!grid[neighbor.x][neighbor.y].open) {
                    openList.nodes[openList.count++] = neighbor;
                    grid[neighbor.x][neighbor.y].open = true;
                }
            }
        }
    }
    printf("No path found!\n");
}

int main() {
    Node start = {0, 0};
    Node end = {9, 9};

    printf("Finding path from (%d, %d) to (%d, %d):\n", start.x, start.y, end.x, end.y);
    aStar(start, end);
    return 0;
}