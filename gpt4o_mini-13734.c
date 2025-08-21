//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: accurate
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
    int count;
} NodeList;

typedef struct {
    Node node;
    float gCost; // Cost from start to current node
    float hCost; // Heuristic cost to target node
    float fCost; // Total cost
    Node* parent; // Pointer to parent node
} PathNode;

typedef struct {
    PathNode nodes[MAX_NODES];
    int count;
} PathNodeList;

Node target;
Node start;

bool isValid(Node node) {
    return (node.x >= 0 && node.x < WIDTH && node.y >= 0 && node.y < HEIGHT);
}

float heuristic(Node a, Node b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

void addNode(NodeList* list, Node node) {
    list->nodes[list->count++] = node;
}

bool isNodeInList(NodeList* list, Node node) {
    for (int i = 0; i < list->count; i++) {
        if (list->nodes[i].x == node.x && list->nodes[i].y == node.y) {
            return true;
        }
    }
    return false;
}

void addPathNode(PathNodeList* list, PathNode pathNode) {
    list->nodes[list->count++] = pathNode;
}

bool isPathNodeInList(PathNodeList* list, Node node) {
    for (int i = 0; i < list->count; i++) {
        if (list->nodes[i].node.x == node.x && list->nodes[i].node.y == node.y) {
            return true;
        }
    }
    return false;
}

PathNode* getLowestFCostNode(PathNodeList* list) {
    PathNode* lowestNode = NULL;
    for (int i = 0; i < list->count; i++) {
        if (!lowestNode || list->nodes[i].fCost < lowestNode->fCost) {
            lowestNode = &list->nodes[i];
        }
    }
    return lowestNode;
}

NodeList getNeighbors(Node current) {
    NodeList neighbors = { .count = 0 };
    Node possibleMoves[] = {
        {current.x - 1, current.y}, // left
        {current.x + 1, current.y}, // right
        {current.x, current.y - 1}, // up
        {current.x, current.y + 1}, // down
    };

    for (int i = 0; i < 4; i++) {
        if (isValid(possibleMoves[i])) {
            addNode(&neighbors, possibleMoves[i]);
        }
    }
    return neighbors;
}

void constructPath(PathNode* node) {
    if (!node) return;
    constructPath(node->parent);
    printf("Path: (%d, %d)\n", node->node.x, node->node.y);
}

void aStar(Node start, Node target) {
    PathNodeList openSet = { .count = 0 };
    PathNodeList closedSet = { .count = 0 };

    PathNode startNode = { start, 0, heuristic(start, target), 0, NULL };
    addPathNode(&openSet, startNode);

    while (openSet.count > 0) {
        PathNode* currentNode = getLowestFCostNode(&openSet);

        if (currentNode->node.x == target.x && currentNode->node.y == target.y) {
            printf("Found target!\n");
            constructPath(currentNode);
            return;
        }
        
        // Move current node to closed set
        addPathNode(&closedSet, *currentNode);
        
        // Remove current node from open set
        for (int i = 0; i < openSet.count; i++) {
            if (openSet.nodes[i].node.x == currentNode->node.x && openSet.nodes[i].node.y == currentNode->node.y) {
                for (int j = i; j < openSet.count - 1; j++) {
                    openSet.nodes[j] = openSet.nodes[j + 1];
                }
                openSet.count--;
                break;
            }
        }

        // Get neighbors
        NodeList neighbors = getNeighbors(currentNode->node);
        for (int i = 0; i < neighbors.count; i++) {
            Node neighbor = neighbors.nodes[i];

            // Ignore the neighbor if it's in the closed set
            if (isPathNodeInList(&closedSet, neighbor)) continue;

            float tentativeGCost = currentNode->gCost + 1; // Assumes cost between neighbors is 1
            if (!isPathNodeInList(&openSet, neighbor)) {
                // New node
                PathNode newPathNode = { neighbor, tentativeGCost, heuristic(neighbor, target), 0, currentNode };
                newPathNode.fCost = newPathNode.gCost + newPathNode.hCost;
                addPathNode(&openSet, newPathNode);
            } else {
                // If this path is better, update the existing node
                for (int j = 0; j < openSet.count; j++) {
                    if (openSet.nodes[j].node.x == neighbor.x && openSet.nodes[j].node.y == neighbor.y) {
                        if (tentativeGCost < openSet.nodes[j].gCost) {
                            openSet.nodes[j].gCost = tentativeGCost;
                            openSet.nodes[j].fCost = tentativeGCost + heuristic(neighbor, target);
                            openSet.nodes[j].parent = currentNode;
                        }
                        break;
                    }
                }
            }
        }
    }

    printf("No path found!\n");
}

int main() {
    start.x = 0;
    start.y = 0;
    target.x = 7;
    target.y = 5;

    aStar(start, target);
    return 0;
}