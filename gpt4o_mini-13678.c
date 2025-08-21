//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define N 10 // Size of the grid
#define MAX_INT INT_MAX

// Structure to represent a cell in the grid
typedef struct {
    int x, y;
} Cell;

// A structure to represent a priority queue
typedef struct {
    Cell* cells;
    int* costs;
    int size;
} MinHeap;

MinHeap* createMinHeap(int capacity) {
    MinHeap* minHeap = (MinHeap*)malloc(sizeof(MinHeap));
    minHeap->cells = (Cell*)malloc(capacity * sizeof(Cell));
    minHeap->costs = (int*)malloc(capacity * sizeof(int));
    minHeap->size = 0;
    return minHeap;
}

void swap(Cell* a, Cell* b) {
    Cell temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(MinHeap* minHeap, int idx) {
    int smallest = idx, left = 2 * idx + 1, right = 2 * idx + 2;

    if (left < minHeap->size && minHeap->costs[left] < minHeap->costs[smallest])
        smallest = left;

    if (right < minHeap->size && minHeap->costs[right] < minHeap->costs[smallest])
        smallest = right;

    if (smallest != idx) {
        swap(&minHeap->cells[idx], &minHeap->cells[smallest]);
        int temp = minHeap->costs[idx];
        minHeap->costs[idx] = minHeap->costs[smallest];
        minHeap->costs[smallest] = temp;
        minHeapify(minHeap, smallest);
    }
}

bool isEmpty(MinHeap* minHeap) {
    return minHeap->size == 0;
}

void insertMinHeap(MinHeap* minHeap, Cell cell, int cost) {
    minHeap->cells[minHeap->size] = cell;
    minHeap->costs[minHeap->size] = cost;
    minHeap->size++;

    for (int i = minHeap->size / 2 - 1; i >= 0; i--)
        minHeapify(minHeap, i);
}

Cell extractMin(MinHeap* minHeap) {
    Cell minCell = minHeap->cells[0];
    minHeap->cells[0] = minHeap->cells[minHeap->size - 1];
    minHeap->costs[0] = minHeap->costs[minHeap->size - 1];
    minHeap->size--;
    minHeapify(minHeap, 0);
    return minCell;
}

// Function to check if a cell is valid
bool isValid(int grid[N][N], bool visited[N][N], int row, int col) {
    return (row >= 0 && col >= 0 && row < N && col < N && grid[row][col] == 0 && !visited[row][col]);
}

// A utility function to implement pathfinding using Dijkstra's Algorithm
void dijkstra(int grid[N][N], Cell src, Cell dest) {
    int cost[N][N];
    bool visited[N][N];

    // Initialize cost and visited
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cost[i][j] = MAX_INT;
            visited[i][j] = false;
        }
    }

    cost[src.x][src.y] = 0;

    MinHeap* minHeap = createMinHeap(N * N);
    insertMinHeap(minHeap, src, 0);

    while (!isEmpty(minHeap)) {
        Cell current = extractMin(minHeap);
        visited[current.x][current.y] = true;

        // If we reached the destination
        if (current.x == dest.x && current.y == dest.y) {
            printf("Minimum cost to reach (%d, %d): %d\n", dest.x, dest.y, cost[dest.x][dest.y]);
            return;
        }

        // Possible movements (up, down, left, right)
        int rowMoves[] = {-1, 1, 0, 0};
        int colMoves[] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            int newRow = current.x + rowMoves[i];
            int newCol = current.y + colMoves[i];

            if (isValid(grid, visited, newRow, newCol)) {
                if (cost[current.x][current.y] + 1 < cost[newRow][newCol]) {
                    cost[newRow][newCol] = cost[current.x][current.y] + 1;
                    Cell neighbor = {newRow, newCol};
                    insertMinHeap(minHeap, neighbor, cost[newRow][newCol]);
                }
            }
        }
    }
    
    printf("Destination not reachable.\n");
}

int main() {
    int grid[N][N] = {
        {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 1, 0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 0, 1, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 0, 1, 0, 0}
    };

    Cell src = {0, 0}; // Starting point
    Cell dest = {9, 9}; // Destination point

    printf("Pathfinding from (%d, %d) to (%d, %d)\n", src.x, src.y, dest.x, dest.y);
    dijkstra(grid, src, dest);

    return 0;
}