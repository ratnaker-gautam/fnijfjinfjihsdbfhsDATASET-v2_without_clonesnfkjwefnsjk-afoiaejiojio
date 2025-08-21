//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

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
    int gCost; // Cost from start to current node
    int hCost; // Heuristic cost to target
    int fCost; // Total cost
    Node parent;
} NodeData;

typedef struct {
    NodeData grid[WIDTH][HEIGHT];
    bool closedSet[WIDTH][HEIGHT];
    bool openSet[WIDTH][HEIGHT];
} PathFinder;

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

Node createNode(int x, int y) {
    Node n = {x, y};
    return n;
}

bool isValidNode(Node n) {
    return n.x >= 0 && n.x < WIDTH && n.y >= 0 && n.y < HEIGHT;
}

void addNode(NodeList* list, Node node) {
    list->nodes[list->count++] = node;
}

bool containsNode(NodeList* list, Node node) {
    for (int i = 0; i < list->count; i++) {
        if (list->nodes[i].x == node.x && list->nodes[i].y == node.y) {
            return true;
        }
    }
    return false;
}

NodeList getNeighbors(Node n) {
    NodeList neighbors = {.count = 0};
    Node potentialMoves[4] = {
        createNode(n.x - 1, n.y),
        createNode(n.x + 1, n.y),
        createNode(n.x, n.y - 1),
        createNode(n.x, n.y + 1)
    };

    for (int i = 0; i < 4; i++) {
        if (isValidNode(potentialMoves[i])) {
            addNode(&neighbors, potentialMoves[i]);
        }
    }
    
    return neighbors;
}

PathFinder initializePathFinder() {
    PathFinder pf;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pf.grid[x][y].gCost = INT_MAX;
            pf.grid[x][y].hCost = INT_MAX;
            pf.grid[x][y].fCost = INT_MAX;
            pf.closedSet[x][y] = false;
            pf.openSet[x][y] = false;
        }
    }
    return pf;
}

void findPath(PathFinder* pf, Node start, Node end) {
    pf->grid[start.x][start.y].gCost = 0;
    pf->grid[start.x][start.y].hCost = heuristic(start, end);
    pf->grid[start.x][start.y].fCost = pf->grid[start.x][start.y].hCost;

    NodeList openList = {.count = 0};
    addNode(&openList, start);
    pf->openSet[start.x][start.y] = true;

    while (openList.count > 0) {
        int currentIndex = 0;
        Node currentNode = openList.nodes[0];
        
        for (int i = 1; i < openList.count; i++) {
            Node n = openList.nodes[i];
            if (pf->grid[n.x][n.y].fCost < pf->grid[currentNode.x][currentNode.y].fCost) {
                currentNode = n;
                currentIndex = i;
            }
        }

        if (currentNode.x == end.x && currentNode.y == end.y) {
            printf("Path found from (%d,%d) to (%d,%d)\n", start.x, start.y, end.x, end.y);
            return;
        }

        openList.nodes[currentIndex] = openList.nodes[--openList.count];
        pf->openSet[currentNode.x][currentNode.y] = false;
        pf->closedSet[currentNode.x][currentNode.y] = true;

        NodeList neighbors = getNeighbors(currentNode);
        for (int i = 0; i < neighbors.count; i++) {
            Node neighbor = neighbors.nodes[i];
            if (pf->closedSet[neighbor.x][neighbor.y]) continue;

            int tentativeGCost = pf->grid[currentNode.x][currentNode.y].gCost + 1;

            if (!pf->openSet[neighbor.x][neighbor.y]) {
                addNode(&openList, neighbor);
                pf->openSet[neighbor.x][neighbor.y] = true;
            } else if (tentativeGCost >= pf->grid[neighbor.x][neighbor.y].gCost) {
                continue;
            }

            pf->grid[neighbor.x][neighbor.y].parent = currentNode;
            pf->grid[neighbor.x][neighbor.y].gCost = tentativeGCost;
            pf->grid[neighbor.x][neighbor.y].hCost = heuristic(neighbor, end);
            pf->grid[neighbor.x][neighbor.y].fCost = 
                pf->grid[neighbor.x][neighbor.y].gCost + pf->grid[neighbor.x][neighbor.y].hCost;
        }
    }
    printf("No path found!\n");
}

int main() {
    PathFinder pf = initializePathFinder();
    Node start = createNode(0, 0);
    Node end = createNode(7, 5);

    findPath(&pf, start, end);

    return 0;
}