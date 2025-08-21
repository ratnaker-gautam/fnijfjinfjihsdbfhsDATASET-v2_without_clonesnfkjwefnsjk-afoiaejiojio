//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE 'X'
#define OPEN ' '
#define START 'S'
#define END 'E'

typedef struct {
    int x, y;
    int gCost;       // Cost from start to current node
    int hCost;       // Heuristic cost to end node
    struct Node* parent;
} Node;

char grid[HEIGHT][WIDTH] = {
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', 'X', 'X', 'X', 'X', ' ', 'X', 'X', 'X', ' '},
    {' ', ' ', ' ', ' ', 'X', ' ', ' ', ' ', ' ', ' '},
    {'X', 'X', 'X', ' ', 'X', 'X', 'X', 'X', 'X', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'X', ' '},
    {' ', 'X', 'X', 'X', 'X', 'X', 'X', ' ', 'X', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'E', ' '},
    {'S', 'X', 'X', 'X', 'X', 'X', 'X', 'X', ' ', ' '}
};

void printGrid(Node* path[], int pathLength) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            bool isPath = false;
            for (int k = 0; k < pathLength; k++) {
                if (path[k]->x == j && path[k]->y == i) {
                    isPath = true;
                    break;
                }
            }
            if (isPath) {
                printf("* ");
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

bool isValid(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] != OBSTACLE);
}

Node* createNode(int x, int y, Node* parent) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->x = x;
    newNode->y = y;
    newNode->gCost = parent ? parent->gCost + 1 : 0;
    newNode->hCost = heuristic(x, y, 8, 8); // Goal coordinates (E)
    newNode->parent = parent;

    return newNode;
}

void aStar(int x, int y, Node* path[], int* pathLength) {
    if (x == 8 && y == 8) { // Reached the end point
        path[*pathLength] = createNode(x, y, NULL);
        (*pathLength)++;
        return;
    }
    
    grid[y][x] = '.'; // Mark as visited

    int dx[4] = { 1, -1, 0, 0 };
    int dy[4] = { 0, 0, 1, -1 };

    for (int i = 0; i < 4; i++) {
        int newX = x + dx[i];
        int newY = y + dy[i];

        if (isValid(newX, newY)) {
            Node* nextNode = createNode(newX, newY, path[*pathLength - 1]);
            path[*pathLength - 1] = nextNode;
            
            aStar(newX, newY, path, pathLength);
            
            if (*pathLength > 0 && path[*pathLength - 1]->x == 8 && path[*pathLength - 1]->y == 8) {
                return; // Path found, exit
            }

            free(nextNode);
        }
    }
    grid[y][x] = ' '; // Backtrack
}

int main() {
    Node* path[WIDTH * HEIGHT]; // maximum possible length of the path
    int pathLength = 0;

    int startX = 0, startY = 9; // Starting point (S)
    aStar(startX, startY, path, &pathLength);

    printf("Path from S to E:\n");
    printGrid(path, pathLength);

    // Free allocated nodes in the path
    for (int i = 0; i < pathLength; i++) {
        free(path[i]);
    }

    return 0;
}