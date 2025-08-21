//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 5
#define COL 5

typedef struct {
    int x;
    int y;
    int dist;
} Node;

typedef struct {
    Node nodes[ROW * COL];
    int size;
} MinHeap;

// Function to create a min heap
MinHeap* createMinHeap() {
    MinHeap* minHeap = (MinHeap*)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    return minHeap;
}

// Function to swap two nodes in the min heap
void swap(Node* a, Node* b) {
    Node temp = *a;
    *a = *b;
    *b = temp;
}

// Function to insert a node to the min heap
void insertMinHeap(MinHeap* minHeap, Node node) {
    minHeap->nodes[minHeap->size++] = node;
    for (int i = minHeap->size - 1; i > 0; i--) {
        if (minHeap->nodes[i].dist < minHeap->nodes[(i - 1) / 2].dist) {
            swap(&minHeap->nodes[i], &minHeap->nodes[(i - 1) / 2]);
        } else {
            break;
        }
    }
}

// Function to extract the minimum node from the min heap
Node extractMin(MinHeap* minHeap) {
    Node minNode = minHeap->nodes[0];
    minHeap->nodes[0] = minHeap->nodes[--minHeap->size];
    for (int i = 0; i < minHeap->size;) {
        int smallest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < minHeap->size && minHeap->nodes[left].dist < minHeap->nodes[smallest].dist) {
            smallest = left;
        }
        if (right < minHeap->size && minHeap->nodes[right].dist < minHeap->nodes[smallest].dist) {
            smallest = right;
        }
       
        if (smallest != i) {
            swap(&minHeap->nodes[i], &minHeap->nodes[smallest]);
            i = smallest;
        } else {
            break;
        }
    }
    return minNode;
}

// Function to check if a cell is valid
bool isValid(int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL);
}

// Dijkstra's algorithm to find the shortest path
void dijkstra(int grid[ROW][COL], int startX, int startY, int targetX, int targetY) {
    int dist[ROW][COL];
    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++)
            dist[i][j] = INT_MAX;

    dist[startX][startY] = grid[startX][startY];

    MinHeap* minHeap = createMinHeap();
    Node startNode = {startX, startY, dist[startX][startY]};
    
    insertMinHeap(minHeap, startNode);
    
    while (minHeap->size > 0) {
        Node currentNode = extractMin(minHeap);
        int x = currentNode.x;
        int y = currentNode.y;

        if (x == targetX && y == targetY) {
            printf("Shortest distance from (%d, %d) to (%d, %d) is: %d\n", startX, startY, targetX, targetY, dist[x][y]);
            free(minHeap);
            return;
        }

        int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        
        for (int i = 0; i < 4; i++) {
            int newRow = x + directions[i][0];
            int newCol = y + directions[i][1];
            
            if (isValid(newRow, newCol)) {
                if (dist[newRow][newCol] > dist[x][y] + grid[newRow][newCol]) {
                    dist[newRow][newCol] = dist[x][y] + grid[newRow][newCol];
                    Node nextNode = {newRow, newCol, dist[newRow][newCol]};
                    insertMinHeap(minHeap, nextNode);
                }
            }
        }
    }

    printf("Target (%d, %d) not reachable from (%d, %d)\n", targetX, targetY, startX, startY);
    free(minHeap);
}

int main() {
    int grid[ROW][COL] = {
        {1, 3, 1, 4, 5},
        {2, 1, 2, 1, 1},
        {3, 2, 4, 3, 1},
        {1, 1, 2, 1, 4},
        {2, 1, 1, 1, 1}
    };

    int startX = 0, startY = 0; // Starting position
    int targetX = 4, targetY = 4; // Target position

    dijkstra(grid, startX, startY, targetX, targetY);
    
    return 0;
}