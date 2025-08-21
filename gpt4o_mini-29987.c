//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define GRID_SIZE 10
#define WALL '#'
#define PATH '.'
#define START 'S'
#define TARGET 'T'

typedef struct {
    int x, y;
    int f, g, h; // f = g + h
} Node;

typedef struct {
    Node *nodes;
    int size;
    int capacity;
} NodeList;

void initNodeList(NodeList *list, int capacity) {
    list->nodes = malloc(sizeof(Node) * capacity);
    list->size = 0;
    list->capacity = capacity;
}

void addNode(NodeList *list, Node node) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->nodes = realloc(list->nodes, sizeof(Node) * list->capacity);
    }
    list->nodes[list->size++] = node;
}

Node popNode(NodeList *list) {
    Node bestNode = list->nodes[0];
    int bestIndex = 0;

    for (int i = 1; i < list->size; i++) {
        if (list->nodes[i].f < bestNode.f) {
            bestNode = list->nodes[i];
            bestIndex = i;
        }
    }

    list->nodes[bestIndex] = list->nodes[--list->size];
    return bestNode;
}

bool isInList(NodeList *list, int x, int y) {
    for (int i = 0; i < list->size; i++) {
        if (list->nodes[i].x == x && list->nodes[i].y == y) {
            return true;
        }
    }
    return false;
}

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2); // Manhattan distance
}

void reconstructPath(char grid[GRID_SIZE][GRID_SIZE], Node cameFrom[GRID_SIZE][GRID_SIZE], Node target) {
    Node current = target;
    while (cameFrom[current.x][current.y].x != -1) {
        grid[current.x][current.y] = '*';
        current = cameFrom[current.x][current.y];
    }
}

void aStar(char grid[GRID_SIZE][GRID_SIZE], int startX, int startY, int targetX, int targetY) {
    NodeList openSet;
    initNodeList(&openSet, 10);
    Node cameFrom[GRID_SIZE][GRID_SIZE];

    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            cameFrom[i][j] = (Node){-1, -1, INT_MAX, INT_MAX, INT_MAX};

    Node start = {startX, startY, 0, 0, heuristic(startX, startY, targetX, targetY)};
    addNode(&openSet, start);
    cameFrom[startX][startY] = (Node){-1, -1, 0, 0, start.h};

    while (openSet.size > 0) {
        Node current = popNode(&openSet);
        
        if (current.x == targetX && current.y == targetY) {
            reconstructPath(grid, cameFrom, current);
            return;
        }

        int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (int i = 0; i < 4; i++) {
            int newX = current.x + directions[i][0];
            int newY = current.y + directions[i][1];

            if (newX < 0 || newX >= GRID_SIZE || newY < 0 || newY >= GRID_SIZE) continue;
            if (grid[newX][newY] == WALL) continue;

            int newG = current.g + 1;
            int newH = heuristic(newX, newY, targetX, targetY);
            int newF = newG + newH;

            if (!isInList(&openSet, newX, newY) || newG < cameFrom[newX][newY].g) {
                cameFrom[newX][newY] = current;
                Node neighbor = {newX, newY, newF, newG, newH};
                if (!isInList(&openSet, newX, newY)) {
                    addNode(&openSet, neighbor);
                }
            }
        }
    }
}

void printGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    char grid[GRID_SIZE][GRID_SIZE] = {
        {'.', '.', '.', '#', '.', '.', '.', '.', '.', '.'},
        {'.', '#', '.', '#', '.', '#', '#', '#', '#', '.'},
        {'.', '#', '.', '.', '.', '.', '#', '.', '.', '.'},
        {'.', '#', '#', '#', '#', '.', '#', '#', '.', '.'},
        {'.', '.', '.', '#', '.', '.', '.', '#', '.', 'T'},
        {'#', '#', '#', '#', '#', '#', '.', '#', '.', '.'},
        {'.', '.', '.', '.', '.', '#', '.', '#', '#', '#'},
        {'.', '#', '#', '#', '.', '#', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '#', '#', '#', '#', '.'},
        {'S', '#', '#', '#', '#', '.', '.', '.', '.', '.'},
    };

    printf("Initial Grid:\n");
    printGrid(grid);
    aStar(grid, 9, 0, 4, 9);
    
    printf("\nPath Found:\n");
    printGrid(grid);

    return 0;
}