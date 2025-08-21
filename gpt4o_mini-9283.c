//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#define ROW 10
#define COL 10

// Structure for the points
typedef struct Point {
    int x, y;
} Point;

// Structure for the queue used in BFS
typedef struct Queue {
    Point *points;
    int front, rear, size;
} Queue;

// Function to create a queue of given capacity
Queue* createQueue(int capacity) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->points = (Point*)malloc(capacity * sizeof(Point));
    queue->front = queue->size = 0;
    queue->rear = capacity - 1; // This is important, see the enqueue
    return queue;
}

// Queue is full when size becomes equal to the capacity
bool isFull(Queue* queue) {
    return (queue->size == (queue->rear + 1) % (ROW * COL));
}

// Queue is empty when size is 0
bool isEmpty(Queue* queue) {
    return (queue->size == 0);
}

// Function to add an item to queue
void enqueue(Queue* queue, Point item) {
    if (isFull(queue)) {
        return;
    }
    queue->rear = (queue->rear + 1) % (ROW * COL);
    queue->points[queue->rear] = item;
    queue->size++;
}

// Function to remove an item from queue
Point dequeue(Queue* queue) {
    if (isEmpty(queue)) {
        Point p = {-1, -1}; // Return an invalid point
        return p;
    }
    Point item = queue->points[queue->front];
    queue->front = (queue->front + 1) % (ROW * COL);
    queue->size--;
    return item;
}

// Check if the coordinates are valid
bool isValid(int row, int col, bool visited[ROW][COL]) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL && !visited[row][col]);
}

// BFS algorithm to find the shortest path from source to destination
void bfs(int grid[ROW][COL], Point src, Point dest) {
    if (grid[src.x][src.y] == 0 || grid[dest.x][dest.y] == 0) {
        printf("No path exists.\n");
        return;
    }

    bool visited[ROW][COL];
    memset(visited, false, sizeof(visited));
  
    visited[src.x][src.y] = true;
  
    Queue* queue = createQueue(ROW * COL);
    enqueue(queue, src);
  
    // Possible movements: Up, Down, Left, Right
    int row[] = {-1, 1, 0, 0};
    int col[] = {0, 0, -1, 1};
  
    while (!isEmpty(queue)) {
        Point curr = dequeue(queue);
  
        // If we have reached the destination
        if (curr.x == dest.x && curr.y == dest.y) {
            printf("Reached destination (%d, %d)!\n", dest.x, dest.y);
            return;
        }
  
        // Explore adjacent cells
        for (int i = 0; i < 4; i++) {
            int adjRow = curr.x + row[i];
            int adjCol = curr.y + col[i];
  
            if (isValid(adjRow, adjCol, visited) && grid[adjRow][adjCol] == 1) {
                visited[adjRow][adjCol] = true;
                Point adjPoint = {adjRow, adjCol};
                enqueue(queue, adjPoint);
            }
        }
    }
  
    printf("No path found.\n");
}

// Function to display the grid
void displayGrid(int grid[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int grid[ROW][COL] = {
        {1, 1, 0, 1, 1, 0, 1, 1, 1, 1},
        {0, 1, 0, 1, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 0, 1, 1, 1, 1, 0, 0},
        {1, 0, 1, 0, 0, 0, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 0, 0, 0, 0, 1},
        {0, 0, 0, 0, 1, 1, 1, 1, 0, 1},
        {1, 1, 1, 1, 0, 0, 0, 1, 1, 1},
        {1, 0, 0, 1, 1, 1, 1, 0, 0, 1},
        {1, 1, 1, 0, 1, 0, 0, 1, 1, 1},
        {0, 1, 1, 1, 1, 1, 0, 1, 0, 1}
    };

    Point source = {0, 0};
    Point destination = {9, 9};

    printf("Grid:\n");
    displayGrid(grid);
  
    printf("Finding path from (%d, %d) to (%d, %d)...\n", source.x, source.y, destination.x, destination.y);
    bfs(grid, source, destination);
  
    return 0;
}