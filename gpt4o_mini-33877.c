//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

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
    Node parent;
    float g; // Cost from start to current node
    float h; // Heuristic cost to the goal
    float f; // g + h
} AStarNode;

NodeList openList;
NodeList closedList;
AStarNode aStarNodes[MAX_NODES];
bool grid[WIDTH][HEIGHT];

float heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

bool isNodeInList(NodeList *list, Node node) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].x == node.x && list->nodes[i].y == node.y) {
            return true;
        }
    }
    return false;
}

void addNodeToList(NodeList *list, Node node) {
    list->nodes[list->size++] = node;
}

void removeNodeFromList(NodeList *list, Node node) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].x == node.x && list->nodes[i].y == node.y) {
            for (int j = i; j < list->size - 1; j++) {
                list->nodes[j] = list->nodes[j + 1];
            }
            list->size--;
            break;
        }
    }
}

int getNodeIndex(Node node) {
    return node.y * WIDTH + node.x;
}

bool isValid(Node node) {
    if (node.x < 0 || node.x >= WIDTH || node.y < 0 || node.y >= HEIGHT) return false;
    return grid[node.x][node.y] == 0; // 0: free, 1: blocked
}

void reconstructPath(Node start, Node goal) {
    Node current = goal;
    while (current.x != start.x || current.y != start.y) {
        printf("(%d, %d) <- ", current.x, current.y);
        current = aStarNodes[getNodeIndex(current)].parent;
    }
    printf("(%d, %d)\n", start.x, start.y);
}

void aStar(Node start, Node goal) {
    addNodeToList(&openList, start);
    aStarNodes[getNodeIndex(start)].g = 0.0;
    aStarNodes[getNodeIndex(start)].h = heuristic(start, goal);
    aStarNodes[getNodeIndex(start)].f = aStarNodes[getNodeIndex(start)].g + aStarNodes[getNodeIndex(start)].h;

    while (openList.size > 0) {
        Node current = openList.nodes[0];
        for (int i = 1; i < openList.size; i++) {
            if (aStarNodes[getNodeIndex(openList.nodes[i])].f < aStarNodes[getNodeIndex(current)].f) {
                current = openList.nodes[i];
            }
        }

        if (current.x == goal.x && current.y == goal.y) {
            printf("Path found:\n");
            reconstructPath(start, current);
            return;
        }

        removeNodeFromList(&openList, current);
        addNodeToList(&closedList, current);

        Node neighbors[4] = {
            {current.x, current.y - 1}, // up
            {current.x + 1, current.y}, // right
            {current.x, current.y + 1}, // down
            {current.x - 1, current.y}  // left
        };

        for (int i = 0; i < 4; i++) {
            Node neighbor = neighbors[i];

            if (!isValid(neighbor) || isNodeInList(&closedList, neighbor)) {
                continue;
            }

            float gCost = aStarNodes[getNodeIndex(current)].g + 1.0;
            bool inOpenList = isNodeInList(&openList, neighbor);

            if (!inOpenList || gCost < aStarNodes[getNodeIndex(neighbor)].g) {
                aStarNodes[getNodeIndex(neighbor)].parent = current;
                aStarNodes[getNodeIndex(neighbor)].g = gCost;
                aStarNodes[getNodeIndex(neighbor)].h = heuristic(neighbor, goal);
                aStarNodes[getNodeIndex(neighbor)].f = aStarNodes[getNodeIndex(neighbor)].g + aStarNodes[getNodeIndex(neighbor)].h;

                if (!inOpenList) {
                    addNodeToList(&openList, neighbor);
                }
            }
        }
    }

    printf("No path found!\n");
}

int main() {
    // Initialize grid (0: free, 1: blocked)
    for (int i = 0; i < WIDTH; i++)
        for (int j = 0; j < HEIGHT; j++)
            grid[i][j] = 0;

    // Create some obstacles
    grid[1][1] = 1;
    grid[1][2] = 1;
    grid[1][3] = 1;
    grid[2][3] = 1;

    Node start = {0, 0};
    Node goal = {3, 3};

    openList.size = 0;
    closedList.size = 0;

    printf("Starting A* Pathfinding...\n");
    aStar(start, goal);

    return 0;
}