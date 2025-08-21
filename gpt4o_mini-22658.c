//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node *nodes;
    int count;
    int capacity;
} MinHeap;

typedef struct {
    Node parent;
    float gScore;
    float fScore;
    bool openSet;
} NodeInfo;

NodeInfo grid[WIDTH][HEIGHT];
MinHeap openSet;
Node start, end;

void initMinHeap(MinHeap *heap) {
    heap->capacity = 10;
    heap->count = 0;
    heap->nodes = malloc(heap->capacity * sizeof(Node));
}

void push(MinHeap *heap, Node node) {
    if (heap->count == heap->capacity) {
        heap->capacity *= 2;
        heap->nodes = realloc(heap->nodes, heap->capacity * sizeof(Node));
    }
    heap->nodes[heap->count++] = node;
}

Node pop(MinHeap *heap) {
    Node min = heap->nodes[0];
    heap->count--;
    heap->nodes[0] = heap->nodes[heap->count];
    // Here a sorting step should occur to maintain the min-heap property
    // For simplicity, we will not implement it completely in this snippet
    return min;
}

float heuristic(Node a, Node b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void aStar() {
    initMinHeap(&openSet);
    start.x = 0; start.y = 0; // Example start point
    end.x = 9; end.y = 9; // Example endpoint

    grid[start.x][start.y].gScore = 0;
    grid[start.x][start.y].fScore = heuristic(start, end);
    push(&openSet, start);

    while (openSet.count > 0) {
        Node current = pop(&openSet);

        if (current.x == end.x && current.y == end.y) {
            printf("Path found from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
            return;
        }

        for (int x = -1; x <= 1; x++) {
            for (int y = -1; y <= 1; y++) {
                if (fabs(x) == fabs(y)) continue; // Only allow cardinal direction!
                
                Node neighbor = {current.x + x, current.y + y};
                if (neighbor.x < 0 || neighbor.x >= WIDTH || neighbor.y < 0 || neighbor.y >= HEIGHT) continue;

                float tentativeGScore = grid[current.x][current.y].gScore + 1; // assuming cost is 1 for each move

                if (tentativeGScore < grid[neighbor.x][neighbor.y].gScore) {
                    grid[neighbor.x][neighbor.y].parent = current;
                    grid[neighbor.x][neighbor.y].gScore = tentativeGScore;
                    grid[neighbor.x][neighbor.y].fScore = tentativeGScore + heuristic(neighbor, end);
                    if (!grid[neighbor.x][neighbor.y].openSet) {
                        grid[neighbor.x][neighbor.y].openSet = true;
                        push(&openSet, neighbor);
                    }
                }
            }
        }
    }
    printf("No path found from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
}

int main() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].gScore = INFINITY;
            grid[i][j].fScore = INFINITY;
            grid[i][j].openSet = false;
        }
    }

    aStar();
    free(openSet.nodes);
    return 0;
}