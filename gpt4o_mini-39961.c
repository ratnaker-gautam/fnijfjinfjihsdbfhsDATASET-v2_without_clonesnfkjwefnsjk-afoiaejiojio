//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define GRID_WIDTH 10
#define GRID_HEIGHT 10
#define MAX_NODES 100

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int count;
} NodeList;

typedef struct {
    Node pos;
    float f, g, h;
    Node *parent;
} PathNode;

float calculateHeuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

bool isInList(NodeList *list, Node node) {
    for (int i = 0; i < list->count; ++i) {
        if (list->nodes[i].x == node.x && list->nodes[i].y == node.y) {
            return true;
        }
    }
    return false;
}

void addNode(NodeList *list, Node node) {
    if (!isInList(list, node) && list->count < MAX_NODES) {
        list->nodes[list->count++] = node;
    }
}

Node removeNode(NodeList *list) {
    Node lowestNode = { -1, -1 };
    float lowestF = INFINITY;
    
    for (int i = 0; i < list->count; ++i) {
        PathNode *currentNode = (PathNode *) &list->nodes[i];
        if (currentNode->f < lowestF) {
            lowestF = currentNode->f;
            lowestNode = currentNode->pos;
        }
    }
    
    for (int i = 0; i < list->count; ++i) {
        if (list->nodes[i].x == lowestNode.x && list->nodes[i].y == lowestNode.y) {
            for (int j = i; j < list->count - 1; ++j) {
                list->nodes[j] = list->nodes[j + 1];
            }
            list->count--;
            break;
        }
    }
    return lowestNode;
}

bool isNodeTraversable(int grid[GRID_HEIGHT][GRID_WIDTH], Node node) {
    return (node.x >= 0 && node.x < GRID_WIDTH && node.y >= 0 && node.y < GRID_HEIGHT && grid[node.y][node.x] == 0);
}

void printPath(Node *path, int pathLength) {
    for (int i = 0; i < pathLength; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

void aStar(int grid[GRID_HEIGHT][GRID_WIDTH], Node start, Node goal) {
    NodeList openSet = { .count = 0 };
    NodeList closedSet = { .count = 0 };
    PathNode pathNodes[MAX_NODES] = {0};
    
    PathNode startNode = { .pos = start, .g = 0, .h = calculateHeuristic(start, goal), .f = 0, .parent = NULL };
    addNode(&openSet, start);
    
    while (openSet.count > 0) {
        Node currentNode = removeNode(&openSet);
        addNode(&closedSet, currentNode);
        
        if (currentNode.x == goal.x && currentNode.y == goal.y) {
            Node path[MAX_NODES];
            int pathLength = 0;
            PathNode *pathNode = &pathNodes[currentNode.y * GRID_WIDTH + currentNode.x];
            while (pathNode != NULL) {
                path[pathLength++] = pathNode->pos;
                pathNode = pathNode->parent;
            }
            printPath(path, pathLength);
            return;
        }
        
        Node neighbors[4] = { 
            {currentNode.x+1, currentNode.y}, 
            {currentNode.x-1, currentNode.y}, 
            {currentNode.x, currentNode.y+1}, 
            {currentNode.x, currentNode.y-1} 
        };
        
        for (int i = 0; i < 4; i++) {
            Node neighbor = neighbors[i];
            if (isNodeTraversable(grid, neighbor) && !isInList(&closedSet, neighbor)) {
                float tentativeGScore = pathNodes[currentNode.y * GRID_WIDTH + currentNode.x].g + 1;
                if (!isInList(&openSet, neighbor)) {
                    addNode(&openSet, neighbor);
                } else if (tentativeGScore >= pathNodes[neighbor.y * GRID_WIDTH + neighbor.x].g) {
                    continue;
                }

                pathNodes[neighbor.y * GRID_WIDTH + neighbor.x].pos = neighbor;
                pathNodes[neighbor.y * GRID_WIDTH + neighbor.x].g = tentativeGScore;
                pathNodes[neighbor.y * GRID_WIDTH + neighbor.x].h = calculateHeuristic(neighbor, goal);
                pathNodes[neighbor.y * GRID_WIDTH + neighbor.x].f = pathNodes[neighbor.y * GRID_WIDTH + neighbor.x].g + pathNodes[neighbor.y * GRID_WIDTH + neighbor.x].h;
                pathNodes[neighbor.y * GRID_WIDTH + neighbor.x].parent = &pathNodes[currentNode.y * GRID_WIDTH + currentNode.x];
            }
        }
    }
    printf("Path not found\n");
}

int main() {
    int grid[GRID_HEIGHT][GRID_WIDTH] = {
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 1, 0, 1, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 1, 1, 0, 0, 0, 1, 1},
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 1, 1, 1, 0, 1, 0, 0},
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 1, 0, 1, 1, 1, 1, 1, 0},
        {0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 1, 1, 1, 1, 1, 0}
    };
    
    Node start = {0, 0};
    Node goal = {9, 9};
    
    aStar(grid, start, goal);
    
    return 0;
}