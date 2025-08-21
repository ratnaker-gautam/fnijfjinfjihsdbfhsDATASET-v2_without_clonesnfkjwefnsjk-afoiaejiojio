//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
    int cost;
} Node;

typedef struct {
    Node* nodes;
    int size;
} PriorityQueue;

void initPriorityQueue(PriorityQueue* pq, int size) {
    pq->nodes = (Node*)malloc(size * sizeof(Node));
    pq->size = 0;
}

void push(PriorityQueue* pq, Node node) {
    pq->nodes[pq->size++] = node;
    int i = pq->size - 1;
    while (i > 0 && pq->nodes[i].cost < pq->nodes[(i - 1) / 2].cost) {
        Node temp = pq->nodes[i];
        pq->nodes[i] = pq->nodes[(i - 1) / 2];
        pq->nodes[(i - 1) / 2] = temp;
        i = (i - 1) / 2;
    }
}

Node pop(PriorityQueue* pq) {
    Node result = pq->nodes[0];
    pq->nodes[0] = pq->nodes[--pq->size];
    int i = 0;
    while (i * 2 + 1 < pq->size) {
        int minIndex = i * 2 + 1;
        if (minIndex + 1 < pq->size && pq->nodes[minIndex + 1].cost < pq->nodes[minIndex].cost) {
            minIndex++;
        }
        if (pq->nodes[i].cost <= pq->nodes[minIndex].cost) break;

        Node temp = pq->nodes[i];
        pq->nodes[i] = pq->nodes[minIndex];
        pq->nodes[minIndex] = temp;
        i = minIndex;
    }
    return result;
}

int isWithinBounds(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

void dijkstra(int grid[GRID_SIZE][GRID_SIZE], int startX, int startY, int endX, int endY) {
    int distances[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            distances[i][j] = INT_MAX;
        }
    }
    
    distances[startX][startY] = 0;
    PriorityQueue pq;
    initPriorityQueue(&pq, GRID_SIZE * GRID_SIZE);
    push(&pq, (Node){startX, startY, 0});
    
    int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    
    while (pq.size > 0) {
        Node current = pop(&pq);
        
        if (current.x == endX && current.y == endY) {
            printf("Distance: %d\n", current.cost);
            break;
        }

        for (int i = 0; i < 4; i++) {
            int newX = current.x + directions[i][0];
            int newY = current.y + directions[i][1];
            
            if (isWithinBounds(newX, newY) && grid[newX][newY] == 0) {
                int newCost = current.cost + 1; // Assuming uniform cost for paths
                
                if (newCost < distances[newX][newY]) {
                    distances[newX][newY] = newCost;
                    push(&pq, (Node){newX, newY, newCost});
                }
            }
        }
    }
    
    // Free resources
    free(pq.nodes);
}

void printGrid(int grid[GRID_SIZE][GRID_SIZE], int startX, int startY, int endX, int endY) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == startX && j == startY) {
                printf("S ");
            } else if (i == endX && j == endY) {
                printf("E ");
            } else if (grid[i][j] == 1) {
                printf("# ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main() {
    int grid[GRID_SIZE][GRID_SIZE] = {
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 1, 1, 1, 0, 0},
        {0, 1, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 0, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 1, 0},
    };

    int startX = 0, startY = 0, endX = 9, endY = 9;
    
    printf("Grid:\n");
    printGrid(grid, startX, startY, endX, endY);
    printf("\nFinding shortest path...\n");

    dijkstra(grid, startX, startY, endX, endY);

    return 0;
}