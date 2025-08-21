//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_SIZE 100

typedef struct {
    int x;
    int y;
    int g;
    int h;
    int f;
    struct Node *parent;
} Node;

Node *start;
Node *goal;
Node *grid[MAX_SIZE][MAX_SIZE];

bool closedSet[MAX_SIZE][MAX_SIZE];
bool openSet[MAX_SIZE][MAX_SIZE];

int heuristic(Node *a, Node *b) {
    return abs(a->x - b->x) + abs(a->y - b->y);
}

Node *getLowestFscore() {
    Node *lowest = NULL;
    int lowestF = INT_MAX;
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (openSet[i][j] && grid[i][j]->f < lowestF) {
                lowest = grid[i][j];
                lowestF = grid[i][j]->f;
            }
        }
    }
    return lowest;
}

bool isWalkable(int x, int y) {
    return x >= 0 && x < MAX_SIZE && y >= 0 && y < MAX_SIZE && grid[x][y] != NULL;
}

void addNeighbours(Node *node) {
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int x = node->x + i;
            int y = node->y + j;
            if (!isWalkable(x, y) || closedSet[x][y]) continue;
            Node *neighbour = grid[x][y];
            int gScore = node->g + 1;
            if (!openSet[x][y] || gScore < neighbour->g) {
                neighbour->g = gScore;
                neighbour->h = heuristic(neighbour, goal);
                neighbour->f = neighbour->g + neighbour->h;
                neighbour->parent = node;
                openSet[x][y] = true;
            }
        }
    }
}

void findPath() {
    while (openSet[goal->x][goal->y]) {
        Node *current = getLowestFscore();
        if (current == goal) {
            return;
        }
        openSet[current->x][current->y] = false;
        closedSet[current->x][current->y] = true;
        addNeighbours(current);
    }
}

void printPath() {
    Node *current = goal;
    while (current != start) {
        printf("(%d, %d) -> ", current->x, current->y);
        current = current->parent;
    }
    printf("(%d, %d)\n", start->x, start->y);
}

int main() {
    // Initialize the grid.
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = NULL;
        }
    }

    // Set the start and goal positions.
    start = &grid[0][0];
    goal = &grid[MAX_SIZE-1][MAX_SIZE-1];

    // Set the obstacles.
    grid[1][1] = NULL;
    grid[2][1] = NULL;
    grid[3][1] = NULL;

    // Find the path.
    findPath();

    // Print the path.
    printPath();

    return 0;
}