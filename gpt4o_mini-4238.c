//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10
#define OPEN_LIST_SIZE (WIDTH * HEIGHT)
#define OBSTACLE -1
#define PATH 1
#define EMPTY 0

typedef struct {
    int x;
    int y;
} Node;

typedef struct {
    Node nodes[OPEN_LIST_SIZE];
    int size;
} OpenList;

typedef struct {
    int gCost;
    int hCost;
    int fCost;
    bool inClosedList;
    bool inOpenList;
} NodeData;

int grid[HEIGHT][WIDTH] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, -1, -1, 0, -1, -1, -1, -1, -1, 0},
    {0, 0, 0, 0, 0, -1, 0, 0, 0, 0},
    {0, -1, -1, -1, -1, -1, -1, -1, 0, 0},
    {0, 0, 0, 0, 0, -1, 0, 0, 0, 0},
    {0, -1, -1, -1, -1, -1, -1, 0, -1, 0},
    {0, 0, 0, 0, 0, -1, 0, 0, 0, 0},
    {0, -1, -1, -1, -1, -1, -1, -1, -1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, -1, -1, -1, -1, -1, -1, 0, -1, 0}
};

NodeData nodeData[HEIGHT][WIDTH];

void initializeNodeData() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            nodeData[i][j].gCost = INT_MAX;
            nodeData[i][j].hCost = INT_MAX;
            nodeData[i][j].fCost = INT_MAX;
            nodeData[i][j].inClosedList = false;
            nodeData[i][j].inOpenList = false;
        }
    }
}

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void pushOpenList(OpenList *openList, Node node) {
    if (openList->size < OPEN_LIST_SIZE) {
        openList->nodes[openList->size++] = node;
    }
}

Node popOpenList(OpenList *openList) {
    Node bestNode = openList->nodes[0];
    int bestIndex = 0;
    for (int i = 1; i < openList->size; i++) {
        if (nodeData[openList->nodes[i].y][openList->nodes[i].x].fCost < 
            nodeData[bestNode.y][bestNode.x].fCost) {
            bestNode = openList->nodes[i];
            bestIndex = i;
        }
    }
    openList->nodes[bestIndex] = openList->nodes[--openList->size];
    return bestNode;
}

bool isWalkable(Node node) {
    return (node.x >= 0 && node.x < WIDTH && node.y >= 0 && node.y < HEIGHT && grid[node.y][node.x] != OBSTACLE);
}

void reconstructPath(Node cameFrom[][WIDTH], Node current) {
    while (current.x != -1 && current.y != -1) {
        grid[current.y][current.x] = PATH;
        current = cameFrom[current.y][current.x];
    }
}

void aStar(Node start, Node goal) {
    OpenList openList = {.size = 0};
    Node cameFrom[HEIGHT][WIDTH] = {{-1,-1}}; 
    initializeNodeData();

    nodeData[start.y][start.x].gCost = 0;
    nodeData[start.y][start.x].hCost = heuristic(start, goal);
    nodeData[start.y][start.x].fCost = nodeData[start.y][start.x].hCost;
    pushOpenList(&openList, start);

    while (openList.size > 0) {
        Node current = popOpenList(&openList);

        if (current.x == goal.x && current.y == goal.y) {
            reconstructPath(cameFrom, current);
            return;
        }
        
        nodeData[current.y][current.x].inClosedList = true;

        int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        for (int i = 0; i < 4; i++) {
            Node neighbour = {current.x + directions[i][0], current.y + directions[i][1]};

            if (!isWalkable(neighbour) || nodeData[neighbour.y][neighbour.x].inClosedList) 
                continue;

            int tentativeGCost = nodeData[current.y][current.x].gCost + 1;

            if (!nodeData[neighbour.y][neighbour.x].inOpenList) {
                pushOpenList(&openList, neighbour);
                nodeData[neighbour.y][neighbour.x].inOpenList = true;
            } else if (tentativeGCost >= nodeData[neighbour.y][neighbour.x].gCost) {
                continue;
            }

            cameFrom[neighbour.y][neighbour.x] = current;
            nodeData[neighbour.y][neighbour.x].gCost = tentativeGCost;
            nodeData[neighbour.y][neighbour.x].hCost = heuristic(neighbour, goal);
            nodeData[neighbour.y][neighbour.x].fCost = nodeData[neighbour.y][neighbour.x].gCost + nodeData[neighbour.y][neighbour.x].hCost;
        }
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == OBSTACLE) {
                printf("# ");
            } else if (grid[i][j] == PATH) {
                printf(". ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    Node start = {0, 0};
    Node goal = {9, 9};
    aStar(start, goal);
    printGrid();
    return 0;
}