//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define GRID_SIZE 10
#define NUM_PLAYERS 2

typedef struct {
    int x, y;
    int cost;
} Node;

typedef struct {
    Node *nodes;
    int size;
} MinHeap;

bool isValid(int x, int y, bool visited[GRID_SIZE][GRID_SIZE]) {
    return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && !visited[x][y];
}

MinHeap *createMinHeap(int capacity) {
    MinHeap *minHeap = (MinHeap *)malloc(sizeof(MinHeap));
    minHeap->nodes = (Node *)malloc(capacity * sizeof(Node));
    minHeap->size = 0;
    return minHeap;
}

void insertMinHeap(MinHeap *minHeap, Node node) {
    minHeap->nodes[minHeap->size++] = node;
}

Node extractMin(MinHeap *minHeap) {
    Node minNode = minHeap->nodes[0];
    minHeap->nodes[0] = minHeap->nodes[--minHeap->size];
    return minNode;
}

void dijkstra(int grid[GRID_SIZE][GRID_SIZE], int startX, int startY, int goalX, int goalY) {
    int cost[GRID_SIZE][GRID_SIZE];
    bool visited[GRID_SIZE][GRID_SIZE] = {false};
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            cost[i][j] = INT_MAX;
        }
    }

    MinHeap *minHeap = createMinHeap(GRID_SIZE * GRID_SIZE);
    cost[startX][startY] = 0;
    insertMinHeap(minHeap, (Node){startX, startY, 0});

    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    while (minHeap->size > 0) {
        Node current = extractMin(minHeap);
        int x = current.x;
        int y = current.y;

        if (visited[x][y]) continue;
        visited[x][y] = true;

        if (x == goalX && y == goalY) {
            printf("Path found to (%d, %d) with cost: %d\n", goalX, goalY, cost[x][y]);
            free(minHeap->nodes);
            free(minHeap);
            return;
        }

        for (int i = 0; i < 4; i++) {
            int newX = x + directions[i][0];
            int newY = y + directions[i][1];

            if (isValid(newX, newY, visited) && cost[newX][newY] > cost[x][y] + grid[newX][newY]) {
                cost[newX][newY] = cost[x][y] + grid[newX][newY];
                insertMinHeap(minHeap, (Node){newX, newY, cost[newX][newY]});
            }
        }
    }

    printf("No path found to (%d, %d)\n", goalX, goalY);
    free(minHeap->nodes);
    free(minHeap);
}

int main() {
    int grid[GRID_SIZE][GRID_SIZE] = {
        {1, 2, 1, 0, 0, 1, 1, 1, 2, 1},
        {1, 1, 1, 1, 0, 1, 0, 0, 1, 1},
        {0, 1, 1, 1, 1, 1, 1, 0, 1, 1},
        {1, 1, 0, 0, 0, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 0, 0, 1, 0, 0},
        {1, 0, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 1, 1, 0, 0, 0, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 1, 0, 2, 1, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    };

    for (int player = 0; player < NUM_PLAYERS; player++) {
        int startX = rand() % GRID_SIZE;
        int startY = rand() % GRID_SIZE;
        int goalX = rand() % GRID_SIZE;
        int goalY = rand() % GRID_SIZE;

        printf("Player %d starting at (%d, %d) looking to reach (%d, %d)\n", 
                player + 1, startX, startY, goalX, goalY);
        dijkstra(grid, startX, startY, goalX, goalY);
    }

    return 0;
}