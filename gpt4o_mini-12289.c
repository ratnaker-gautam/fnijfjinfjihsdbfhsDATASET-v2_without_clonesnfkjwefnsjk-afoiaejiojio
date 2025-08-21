//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define GRID_WIDTH 10
#define GRID_HEIGHT 10
#define MAX_LIST_SIZE 100

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[MAX_LIST_SIZE];
    int count;
} NodeList;

typedef struct {
    Node parent;
    float gCost;
    float hCost;
    float fCost;
    bool walkable;
    bool closed;
} NodeData;

// Function declarations
void initializeGrid(NodeData grid[GRID_WIDTH][GRID_HEIGHT]);
void displayGrid(NodeData grid[GRID_WIDTH][GRID_HEIGHT], Node start, Node end);
void addToOpenList(NodeList *openList, Node node);
bool isInOpenList(NodeList openList, Node node);
bool isInClosedList(NodeList closedList, Node node);
float heuristic(Node a, Node b);
Node getLowestFCostNode(NodeList openList, NodeData grid[GRID_WIDTH][GRID_HEIGHT]);
void reconstructPath(NodeData grid[GRID_WIDTH][GRID_HEIGHT], Node current, Node start);
void aStar(NodeData grid[GRID_WIDTH][GRID_HEIGHT], Node start, Node end);
void getNeighbors(Node current, Node neighbors[4]);

int main() {
    NodeData grid[GRID_WIDTH][GRID_HEIGHT];
    initializeGrid(grid);

    Node start = {0, 0};
    Node end = {7, 8};

    grid[1][1].walkable = false; // Add obstacles
    grid[1][2].walkable = false;
    grid[1][3].walkable = false;
    grid[2][3].walkable = false;
    grid[3][3].walkable = false;

    displayGrid(grid, start, end);
    aStar(grid, start, end);

    return 0;
}

void initializeGrid(NodeData grid[GRID_WIDTH][GRID_HEIGHT]) {
    for (int x = 0; x < GRID_WIDTH; x++) {
        for (int y = 0; y < GRID_HEIGHT; y++) {
            grid[x][y].parent.x = -1;
            grid[x][y].parent.y = -1;
            grid[x][y].gCost = INFINITY;
            grid[x][y].hCost = 0;
            grid[x][y].fCost = INFINITY;
            grid[x][y].walkable = true;
            grid[x][y].closed = false;
        }
    }
}

void displayGrid(NodeData grid[GRID_WIDTH][GRID_HEIGHT], Node start, Node end) {
    printf("\nGrid:\n");
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            if (x == start.x && y == start.y) {
                printf(" S ");
            } else if (x == end.x && y == end.y) {
                printf(" E ");
            } else if (!grid[x][y].walkable) {
                printf(" X ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

void addToOpenList(NodeList *openList, Node node) {
    openList->nodes[openList->count++] = node;
}

bool isInOpenList(NodeList openList, Node node) {
    for (int i = 0; i < openList.count; i++) {
        if (openList.nodes[i].x == node.x && openList.nodes[i].y == node.y) {
            return true;
        }
    }
    return false;
}

bool isInClosedList(NodeList closedList, Node node) {
    for (int i = 0; i < closedList.count; i++) {
        if (closedList.nodes[i].x == node.x && closedList.nodes[i].y == node.y) {
            return true;
        }
    }
    return false;
}

float heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

Node getLowestFCostNode(NodeList openList, NodeData grid[GRID_WIDTH][GRID_HEIGHT]) {
    Node lowest = openList.nodes[0];
    float lowestCost = grid[lowest.x][lowest.y].fCost;

    for (int i = 1; i < openList.count; i++) {
        Node currentNode = openList.nodes[i];
        if (grid[currentNode.x][currentNode.y].fCost < lowestCost) {
            lowest = currentNode;
            lowestCost = grid[currentNode.x][currentNode.y].fCost;
        }
    }
    return lowest;
}

void reconstructPath(NodeData grid[GRID_WIDTH][GRID_HEIGHT], Node current, Node start) {
    while (current.x != start.x || current.y != start.y) {
        printf("Path: (%d, %d)\n", current.x, current.y);
        current = grid[current.x][current.y].parent;
    }
    printf("Path: (%d, %d)\n", start.x, start.y);
}

void aStar(NodeData grid[GRID_WIDTH][GRID_HEIGHT], Node start, Node end) {
    NodeList openList = { .count = 0 };
    NodeList closedList = { .count = 0 };

    grid[start.x][start.y].gCost = 0;
    grid[start.x][start.y].fCost = heuristic(start, end);
    addToOpenList(&openList, start);

    while (openList.count > 0) {
        Node current = getLowestFCostNode(openList, grid);
        
        // Remove current from openList
        for (int i = 0; i < openList.count; i++) {
            if (openList.nodes[i].x == current.x && openList.nodes[i].y == current.y) {
                openList.nodes[i] = openList.nodes[--openList.count];
                break;
            }
        }

        // Mark as closed
        closedList.nodes[closedList.count++] = current;
        grid[current.x][current.y].closed = true;

        // Check if we reached the end
        if (current.x == end.x && current.y == end.y) {
            reconstructPath(grid, current, start);
            return;
        }

        Node neighbors[4];
        getNeighbors(current, neighbors);
        for (int i = 0; i < 4; i++) {
            Node neighbor = neighbors[i];
            if (neighbor.x < 0 || neighbor.x >= GRID_WIDTH ||
                neighbor.y < 0 || neighbor.y >= GRID_HEIGHT ||
                !grid[neighbor.x][neighbor.y].walkable || 
                isInClosedList(closedList, neighbor)) {
                continue;
            }

            float gCost = grid[current.x][current.y].gCost + 1; // Assume cost per move is 1
            if (!isInOpenList(openList, neighbor)) {
                addToOpenList(&openList, neighbor);
            } else if (gCost >= grid[neighbor.x][neighbor.y].gCost) {
                continue;
            }

            grid[neighbor.x][neighbor.y].parent = current;
            grid[neighbor.x][neighbor.y].gCost = gCost;
            grid[neighbor.x][neighbor.y].hCost = heuristic(neighbor, end);
            grid[neighbor.x][neighbor.y].fCost = grid[neighbor.x][neighbor.y].gCost + grid[neighbor.x][neighbor.y].hCost;
        }
    }

    printf("No path found!\n");
}

void getNeighbors(Node current, Node neighbors[4]) {
    neighbors[0] = (Node){current.x - 1, current.y}; // Left
    neighbors[1] = (Node){current.x + 1, current.y}; // Right
    neighbors[2] = (Node){current.x, current.y - 1}; // Up
    neighbors[3] = (Node){current.x, current.y + 1}; // Down
}