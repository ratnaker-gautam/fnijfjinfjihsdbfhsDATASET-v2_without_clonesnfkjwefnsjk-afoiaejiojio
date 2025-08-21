//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NODES (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int size;
} NodeList;

typedef struct {
    Node *parent;
    int gCost;
    int hCost;
    bool open;
    bool closed;
} NodeData;

NodeData nodeData[WIDTH][HEIGHT];

void initializeNodeData() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            nodeData[x][y].parent = NULL;
            nodeData[x][y].gCost = 0;
            nodeData[x][y].hCost = 0;
            nodeData[x][y].open = false;
            nodeData[x][y].closed = false;
        }
    }
}

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void addNodeToOpenList(NodeList *openList, Node node) {
    openList->nodes[openList->size++] = node;
}

bool isNodeInOpenList(NodeList *openList, Node node) {
    for (int i = 0; i < openList->size; i++) {
        if (openList->nodes[i].x == node.x && openList->nodes[i].y == node.y) {
            return true;
        }
    }
    return false;
}

Node getLowestFCostNode(NodeList *openList) {
    Node lowest = openList->nodes[0];
    int lowestFCost = nodeData[lowest.x][lowest.y].gCost + nodeData[lowest.x][lowest.y].hCost;

    for (int i = 1; i < openList->size; i++) {
        int fCost = nodeData[openList->nodes[i].x][openList->nodes[i].y].gCost +
                     nodeData[openList->nodes[i].x][openList->nodes[i].y].hCost;
        if (fCost < lowestFCost) {
            lowestFCost = fCost;
            lowest = openList->nodes[i];
        }
    }
    return lowest;
}

bool isValid(Node node) {
    return (node.x >= 0 && node.x < WIDTH && node.y >= 0 && node.y < HEIGHT);
}

void findPath(Node start, Node goal) {
    NodeList openList = {{0}, 0};
    initializeNodeData();

    nodeData[start.x][start.y].open = true;
    addNodeToOpenList(&openList, start);
    
    while (openList.size > 0) {
        Node currentNode = getLowestFCostNode(&openList);
        nodeData[currentNode.x][currentNode.y].closed = true;

        if (currentNode.x == goal.x && currentNode.y == goal.y) {
            printf("Path found!\n");
            Node *node = &goal;
            while (node != NULL) {
                printf("(%d, %d) ", node->x, node->y);
                node = nodeData[node->x][node->y].parent;
            }
            printf("\n");
            return;
        }

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) == abs(dy))
                    continue; // Skip diagonal movements

                Node neighbor = {currentNode.x + dx, currentNode.y + dy};
                if (isValid(neighbor) && !nodeData[neighbor.x][neighbor.y].closed) {
                    int tentativeGCost = nodeData[currentNode.x][currentNode.y].gCost + 1;

                    if (!nodeData[neighbor.x][neighbor.y].open || tentativeGCost < nodeData[neighbor.x][neighbor.y].gCost) {
                        nodeData[neighbor.x][neighbor.y].gCost = tentativeGCost;
                        nodeData[neighbor.x][neighbor.y].hCost = heuristic(neighbor, goal);
                        nodeData[neighbor.x][neighbor.y].parent = &currentNode;
                        if (!nodeData[neighbor.x][neighbor.y].open) {
                            nodeData[neighbor.x][neighbor.y].open = true;
                            addNodeToOpenList(&openList, neighbor);
                        }
                    }
                }
            }
        }
    }
    printf("No path found.\n");
}

int main() {
    Node start = {0, 0};
    Node goal = {9, 9};
    
    printf("Searching for path from (%d, %d) to (%d, %d)\n", start.x, start.y, goal.x, goal.y);
    findPath(start, goal);

    return 0;
}