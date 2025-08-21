//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define GRID_SIZE 10
#define MAX_OPEN_SET 100

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node* nodes;
    int size;
} OpenSet;

typedef struct {
    int g;         // Cost from start to current node
    int h;         // Heuristic cost to target node
    Node parent;   // Parent node for path reconstruction
} NodeData;

NodeData grid[GRID_SIZE][GRID_SIZE];
bool closedSet[GRID_SIZE][GRID_SIZE];
bool gridObstacles[GRID_SIZE][GRID_SIZE];

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void initGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].g = 0;
            grid[i][j].h = 0;
            grid[i][j].parent = (Node){-1, -1};
            closedSet[i][j] = false;
            gridObstacles[i][j] = false;
        }
    }
    // Create some obstacles for demonstration
    gridObstacles[3][4] = true;
    gridObstacles[3][5] = true;
    gridObstacles[4][5] = true;
    gridObstacles[5][5] = true;
}

OpenSet createOpenSet() {
    OpenSet openSet;
    openSet.nodes = malloc(MAX_OPEN_SET * sizeof(Node));
    openSet.size = 0;
    return openSet;
}

void addToOpenSet(OpenSet* openSet, Node node) {
    if (openSet->size < MAX_OPEN_SET) {
        openSet->nodes[openSet->size++] = node;
    }
}

bool isNodeInOpenSet(OpenSet* openSet, Node node) {
    for (int i = 0; i < openSet->size; i++) {
        if (openSet->nodes[i].x == node.x && openSet->nodes[i].y == node.y) {
            return true;
        }
    }
    return false;
}

Node getLowestF(OpenSet* openSet) {
    Node lowest = openSet->nodes[0];
    for (int i = 1; i < openSet->size; i++) {
        int f1 = grid[openSet->nodes[i].x][openSet->nodes[i].y].g + grid[openSet->nodes[i].x][openSet->nodes[i].y].h;
        int f2 = grid[lowest.x][lowest.y].g + grid[lowest.x][lowest.y].h;
        if (f1 < f2) {
            lowest = openSet->nodes[i];
        }
    }
    return lowest;
}

void retracePath(Node start, Node end) {
    Node current = end;
    while (!(current.x == start.x && current.y == start.y)) {
        printf("Path: (%d, %d)\n", current.x, current.y);
        current = grid[current.x][current.y].parent;
    }
    printf("Path: (%d, %d)\n", start.x, start.y);
}

void aStar(Node start, Node target) {
    OpenSet openSet = createOpenSet();
    addToOpenSet(&openSet, start);

    while (openSet.size > 0) {
        Node current = getLowestF(&openSet);

        if (current.x == target.x && current.y == target.y) {
            retracePath(start, current);
            free(openSet.nodes);
            return;
        }

        // Remove current from open set
        for (int i = 0; i < openSet.size; i++) {
            if (openSet.nodes[i].x == current.x && openSet.nodes[i].y == current.y) {
                openSet.nodes[i] = openSet.nodes[--openSet.size];
                break;
            }
        }

        closedSet[current.x][current.y] = true;

        // Check neighbors (up, down, left, right)
        Node neighbors[4] = {{current.x - 1, current.y}, {current.x + 1, current.y}, 
                              {current.x, current.y - 1}, {current.x, current.y + 1}};

        for (int i = 0; i < 4; i++) {
            Node neighbor = neighbors[i];
            if (neighbor.x < 0 || neighbor.y < 0 || neighbor.x >= GRID_SIZE || neighbor.y >= GRID_SIZE 
                || gridObstacles[neighbor.x][neighbor.y] || closedSet[neighbor.x][neighbor.y]) {
                continue;
            }

            int newGCost = grid[current.x][current.y].g + 1; // Assume cost of 1 for each move
            if (newGCost < grid[neighbor.x][neighbor.y].g || !isNodeInOpenSet(&openSet, neighbor)) {
                grid[neighbor.x][neighbor.y].g = newGCost;
                grid[neighbor.x][neighbor.y].h = heuristic(neighbor, target);
                grid[neighbor.x][neighbor.y].parent = current;

                if (!isNodeInOpenSet(&openSet, neighbor)) {
                    addToOpenSet(&openSet, neighbor);
                }
            }
        }
    }

    printf("No path found!\n");
    free(openSet.nodes);
}

int main() {
    initGrid();

    Node start = {0, 0};
    Node target = {7, 8};
    aStar(start, target);
    return 0;
}