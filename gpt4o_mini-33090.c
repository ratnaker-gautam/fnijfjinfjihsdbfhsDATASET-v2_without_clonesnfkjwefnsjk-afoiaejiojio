//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define GRID_SIZE 10
#define OBSTACLE '#'
#define PATH '.'
#define EMPTY ' '
#define START 'S'
#define END 'E'

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node node;
    int g; // cost from start to this node
    int h; // heuristic cost from this node to end
    int f; // total cost
    struct Node* parent;
} NodeData;

typedef struct {
    NodeData* array;
    int size;
} NodeList;

NodeList openList;
NodeList closedList;
char grid[GRID_SIZE][GRID_SIZE];

void initGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY; // Initialize grid to empty
        }
    }
}

void addNodeToList(NodeList* list, NodeData nodeData) {
    list->array[list->size++] = nodeData;
}

bool isNodeInList(NodeList* list, Node node) {
    for (int i = 0; i < list->size; i++) {
        if (list->array[i].node.x == node.x && list->array[i].node.y == node.y) {
            return true;
        }
    }
    return false;
}

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void printPath(NodeData* node) {
    if (node == NULL) return;
    printPath(node->parent);
    if (node->parent != NULL) {
        printf("-> (%d, %d) ", node->node.x, node->node.y);
    }
}

void displayGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void aStar(Node start, Node end) {
    openList.size = 0;
    closedList.size = 0;
    
    NodeData startNode = { start, 0, heuristic(start, end), 0, NULL };
    addNodeToList(&openList, startNode);
    
    while (openList.size > 0) {
        // Find node with lowest f value
        int bestIndex = 0;
        for (int i = 1; i < openList.size; i++) {
            if (openList.array[i].f < openList.array[bestIndex].f) {
                bestIndex = i;
            }
        }

        NodeData currentNode = openList.array[bestIndex];
        if (currentNode.node.x == end.x && currentNode.node.y == end.y) {
            printf("Path found:\n");
            printPath(&currentNode);
            printf("-> (%d, %d)\n", currentNode.node.x, currentNode.node.y);
            return;
        }

        // Move current node to closed list
        addNodeToList(&closedList, currentNode);
        openList.size--;
        for (int i = bestIndex; i < openList.size; i++) {
            openList.array[i] = openList.array[i + 1];
        }

        int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} }; // Right, Down, Left, Up
        for (int i = 0; i < 4; i++) {
            Node neighbor = { currentNode.node.x + directions[i][0], currentNode.node.y + directions[i][1] };

            if (neighbor.x < 0 || neighbor.x >= GRID_SIZE || neighbor.y < 0 || neighbor.y >= GRID_SIZE ||
                grid[neighbor.x][neighbor.y] == OBSTACLE || isNodeInList(&closedList, neighbor)) {
                continue;
            }

            int gCost = currentNode.g + 1;
            NodeData neighborNode = { neighbor, gCost, heuristic(neighbor, end), gCost + heuristic(neighbor, end), &currentNode };
            
            if (!isNodeInList(&openList, neighbor)) {
                addNodeToList(&openList, neighborNode);
            } else {
                for (int j = 0; j < openList.size; j++) {
                    if (openList.array[j].node.x == neighbor.x && openList.array[j].node.y == neighbor.y) {
                        if (gCost < openList.array[j].g) {
                            openList.array[j] = neighborNode; // Update the node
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
    initGrid();
    
    // Set obstacles
    grid[1][2] = OBSTACLE;
    grid[1][3] = OBSTACLE;
    grid[3][4] = OBSTACLE;
    grid[4][4] = OBSTACLE;
    grid[5][1] = OBSTACLE;

    Node start = { 0, 0 }; // Starting point
    Node end = { 7, 7 };   // Destination

    grid[start.x][start.y] = START;
    grid[end.x][end.y] = END;

    printf("Grid:\n");
    displayGrid();

    aStar(start, end);

    return 0;
}