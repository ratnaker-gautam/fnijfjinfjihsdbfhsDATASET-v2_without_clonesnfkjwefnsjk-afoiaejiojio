//Falcon2-11B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODES 1000
#define MAX_DEPTH 100
#define MAX_STEPS 1000

typedef struct node {
    int x;
    int y;
    int cost;
    bool open;
    int parent;
} Node;

Node nodes[MAX_NODES];
int nodeCount = 0;

bool compare(const void* a, const void* b) {
    Node* n1 = (Node*)a;
    Node* n2 = (Node*)b;
    return n1->cost > n2->cost;
}

bool is_valid(int x, int y) {
    return x >= 0 && x < 50 && y >= 0 && y < 50;
}

bool is_wall(int x, int y) {
    // Implement your own logic to check for walls
    return false;
}

int main() {
    // Initialize the grid with walls and starting position
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            if (i == 25 && j == 25) {
                nodes[nodeCount].x = i;
                nodes[nodeCount].y = j;
                nodes[nodeCount].cost = 0;
                nodes[nodeCount].open = true;
                nodes[nodeCount].parent = -1;
                nodeCount++;
            } else if (i == 25 || j == 25) {
                nodes[nodeCount].x = i;
                nodes[nodeCount].y = j;
                nodes[nodeCount].cost = 1;
                nodes[nodeCount].open = true;
                nodes[nodeCount].parent = -1;
                nodeCount++;
            } else {
                nodes[nodeCount].x = i;
                nodes[nodeCount].y = j;
                nodes[nodeCount].cost = 2;
                nodes[nodeCount].open = true;
                nodes[nodeCount].parent = -1;
                nodeCount++;
            }
        }
    }

    // A* pathfinding algorithm
    while (nodeCount > 0) {
        int minIndex = 0;
        int minCost = nodes[0].cost;
        for (int i = 1; i < nodeCount; i++) {
            if (nodes[i].cost < minCost) {
                minCost = nodes[i].cost;
                minIndex = i;
            }
        }
        Node* current = &nodes[minIndex];
        nodes[minIndex].open = false;
        if (current->x == 25 && current->y == 25) {
            printf("Found the exit!\n");
            return 0;
        }
        for (int i = 0; i < nodeCount; i++) {
            if (nodes[i].x == current->x && nodes[i].y == current->y) {
                continue;
            }
            if (is_valid(nodes[i].x + current->x, nodes[i].y + current->y)) {
                int newCost = current->cost + 1;
                if (newCost < nodes[i].cost) {
                    nodes[i].cost = newCost;
                    nodes[i].parent = current->x * 50 + current->y;
                }
            }
        }
        qsort(nodes, nodeCount, sizeof(Node), compare);
        nodeCount--;
    }
    printf("No path found.\n");
    return 0;
}