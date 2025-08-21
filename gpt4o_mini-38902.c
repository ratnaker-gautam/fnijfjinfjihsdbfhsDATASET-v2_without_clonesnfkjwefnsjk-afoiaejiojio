//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define WIDTH 20
#define HEIGHT 20
#define WALL '#'
#define EMPTY '.'
#define START 'S'
#define END 'E'

typedef struct {
    int x;
    int y;
} Position;

typedef struct Node {
    Position pos;
    float gCost;
    float hCost;
    float fCost;
    struct Node *parent;
    bool open;
    bool closed;
} Node;

Node grid[HEIGHT][WIDTH];
Position startPos;
Position endPos;

void initGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 10 < 3) {
                grid[y][x].pos.x = x;
                grid[y][x].pos.y = y;
                grid[y][x].gCost = 0;
                grid[y][x].hCost = 0;
                grid[y][x].fCost = 0;
                grid[y][x].parent = NULL;
                grid[y][x].open = false;
                grid[y][x].closed = false;
            } else {
                grid[y][x] = (Node){ .pos = {x, y}, .gCost = 0, .hCost = 0, .fCost = 0, .parent = NULL, .open = false, .closed = false };
            }
        }
    }
    startPos = (Position){0, 0};  // Start position
    endPos = (Position){WIDTH - 1, HEIGHT - 1};  // End position
    grid[startPos.y][startPos.x].gCost = 0;
    grid[startPos.y][startPos.x].hCost = 0;
    grid[endPos.y][endPos.x].gCost = 0;
    grid[endPos.y][endPos.x].hCost = 0;
}

float heuristic(Position a, Position b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

void addToOpenList(Node *node) {
    if (!node->open) {
        node->open = true;
    }
}

bool isInOpenList(Node *node) {
    return node->open;
}

bool isInClosedList(Node *node) {
    return node->closed;
}

void markAsClosed(Node *node) {
    node->closed = true;
}

void printGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x].pos.x == startPos.x && grid[y][x].pos.y == startPos.y) {
                printf("%c ", START);
            } else if (grid[y][x].pos.x == endPos.x && grid[y][x].pos.y == endPos.y) {
                printf("%c ", END);
            } else if (grid[y][x].closed) {
                printf("o ");
            } else if (grid[y][x].open) {
                printf("* ");
            } else if ((rand() % 10) < 3) {
                printf("%c ", WALL);
            } else {
                printf("%c ", EMPTY);
            }
        }
        printf("\n");
    }
}

void aStar() {
    Node *currentNode = &grid[startPos.y][startPos.x];
    addToOpenList(currentNode);

    while (currentNode->pos.x != endPos.x || currentNode->pos.y != endPos.y) {
        float lowestFCost = __FLT_MAX__;
        Node *nextNode = NULL;

        for (int y = -1; y <= 1; y++) {
            for (int x = -1; x <= 1; x++) {
                if ((x == 0 && y == 0) || (abs(x) == abs(y))) continue;  // Skip diagonal movements
                int newX = currentNode->pos.x + x;
                int newY = currentNode->pos.y + y;

                if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
                    Node *neighbor = &grid[newY][newX];

                    if (isInClosedList(neighbor) || neighbor->closed) continue;

                    float newGCost = currentNode->gCost + 1;
                    if (!isInOpenList(neighbor)) {
                        addToOpenList(neighbor);
                    } else if (newGCost >= neighbor->gCost) {
                        continue;  // Not a better path
                    }

                    neighbor->gCost = newGCost;
                    neighbor->hCost = heuristic(neighbor->pos, endPos);
                    neighbor->fCost = neighbor->gCost + neighbor->hCost;
                    neighbor->parent = currentNode;

                    if (neighbor->fCost < lowestFCost) {
                        lowestFCost = neighbor->fCost;
                        nextNode = neighbor;
                    }
                }
            }
        }

        if (nextNode != NULL) {
            markAsClosed(currentNode);
            currentNode = nextNode;
        } else {
            printf("Path not found!\n");
            return;
        }
    }
    
    printf("Path found!\n");
}

int main() {
    srand(time(NULL));
    initGrid();
    printGrid();
    aStar();
    printGrid();
    return 0;
}