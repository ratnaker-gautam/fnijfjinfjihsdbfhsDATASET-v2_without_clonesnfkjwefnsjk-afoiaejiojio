//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>

#define SIZE 10
#define WALL '#'
#define EMPTY '.'
#define START 'S'
#define GOAL 'G'
#define PATH '*'

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[SIZE * SIZE];
    int count;
} NodeList;

typedef struct {
    Node parent;
    int g; // cost from start to node
    int h; // heuristic cost to goal
    int f; // total cost (g + h)
    bool open; // if node is in the open list
} NodeInfo;

char grid[SIZE][SIZE] = {
    {'.', '.', '.', '.', '.', '.', '#', '#', '#', '.'},
    {'.', '#', '#', '#', '.', '#', '.', '#', '.', '.'},
    {'.', '#', '.', '.', '.', '#', '.', '.', '#', '.'},
    {'.', '#', '.', '#', '#', '#', '#', '#', '#', '.'},
    {'.', '#', '.', '.', '.', '.', '.', '#', 'G', '.'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '#', '#', '#', '#', '#', '#', '#', '#', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '#', '#', '#', '#', '#', '#', '#', '.'}
};

Node start = {0, 0};
Node goal = {4, 8};
NodeInfo nodeInfo[SIZE][SIZE];
NodeList openList = {.count = 0};

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool isValid(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE && (grid[x][y] == EMPTY || grid[x][y] == GOAL);
}

void addToOpenList(Node node, Node parent) {
    nodeInfo[node.x][node.y].parent = parent;
    nodeInfo[node.x][node.y].g = nodeInfo[parent.x][parent.y].g + 1;
    nodeInfo[node.x][node.y].h = heuristic(node, goal);
    nodeInfo[node.x][node.y].f = nodeInfo[node.x][node.y].g + nodeInfo[node.x][node.y].h;
    nodeInfo[node.x][node.y].open = true;

    openList.nodes[openList.count++] = node;
}

Node getLowestF() {
    int minIndex = 0;
    for (int i = 1; i < openList.count; i++) {
        if (nodeInfo[openList.nodes[i].x][openList.nodes[i].y].f < nodeInfo[openList.nodes[minIndex].x][openList.nodes[minIndex].y].f) {
            minIndex = i;
        }
    }
    return openList.nodes[minIndex];
}

void aStar() {
    start = (Node){0, 0};
    goal = (Node){4, 8};
    nodeInfo[start.x][start.y].g = 0;
    nodeInfo[start.x][start.y].h = heuristic(start, goal);
    nodeInfo[start.x][start.y].f = nodeInfo[start.x][start.y].g + nodeInfo[start.x][start.y].h;
    nodeInfo[start.x][start.y].open = true;
    
    addToOpenList(start, start);

    while (openList.count > 0) {
        Node current = getLowestF();
        if (current.x == goal.x && current.y == goal.y) {
            printf("Goal reached!\n");
            return;
        }

        // Remove current from openList
        nodeInfo[current.x][current.y].open = false;
        for (int i = 0; i < openList.count; i++) {
            if (openList.nodes[i].x == current.x && openList.nodes[i].y == current.y) {
                openList.nodes[i] = openList.nodes[--openList.count]; // remove current
                break;
            }
        }

        // Explore neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) == abs(dy)) continue; // Skip diagonals
                int newX = current.x + dx;
                int newY = current.y + dy;

                if (isValid(newX, newY) && !nodeInfo[newX][newY].open) {
                    Node neighbor = {newX, newY};

                    if (nodeInfo[neighbor.x][neighbor.y].open) {
                        // node already in open list
                        if (nodeInfo[neighbor.x][neighbor.y].g > nodeInfo[current.x][current.y].g + 1) {
                            addToOpenList(neighbor, current);
                        }
                    } else {
                        addToOpenList(neighbor, current);
                    }
                }
            }
        }
    }
    printf("No path to goal!\n");
}

void markPath() {
    Node current = goal;
    while (!(current.x == start.x && current.y == start.y)) {
        grid[current.x][current.y] = PATH;
        current = nodeInfo[current.x][current.y].parent;
    }
    grid[start.x][start.y] = START;
}

void printGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    printf("Welcome to the cheerful A* Pathfinding Program!\n");
    grid[start.x][start.y] = START;
    grid[goal.x][goal.y] = GOAL;
    
    printf("Initial grid:\n");
    printGrid();

    aStar();
    markPath();

    printf("Final grid with path:\n");
    printGrid();

    return 0;
}