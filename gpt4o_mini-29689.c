//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // Size of the maze
#define QUEUE_SIZE N*N

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point points[QUEUE_SIZE];
    int front, rear;
} Queue;

void initQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
}

// Adding a point to the queue
void enqueue(Queue *q, Point p) {
    q->points[q->rear] = p;
    q->rear = (q->rear + 1) % QUEUE_SIZE;
}

// Removing a point from the queue
Point dequeue(Queue *q) {
    Point p = q->points[q->front];
    q->front = (q->front + 1) % QUEUE_SIZE;
    return p;
}

// Checking if the queue is empty
bool isQueueEmpty(Queue *q) {
    return q->front == q->rear;
}

// Directions for movement (up, down, left, right)
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

// Maze setup (0 = free, 1 = obstacle)
int maze[N][N] = {
    {0, 0, 1, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0},
    {0, 0, 0, 1, 0}
};

// Function to check if a point is valid for movement
bool isValid(int x, int y, bool visited[N][N]) {
    return (x >= 0) && (x < N) && (y >= 0) && (y < N) && 
           (maze[x][y] == 0) && (!visited[x][y]);
}

// Function to find the path using BFS
void findPath(Point start, Point end) {
    bool visited[N][N] = {false};
    Queue q;
    initQueue(&q);
    
    Point parent[N][N];
    visited[start.x][start.y] = true;
    enqueue(&q, start);
    
    while (!isQueueEmpty(&q)) {
        Point current = dequeue(&q);

        // If we reach the end point, backtrack to find the path
        if (current.x == end.x && current.y == end.y) {
            printf("Path: ");
            Point p = current;
            while (p.x != start.x || p.y != start.y) {
                printf("(%d,%d) <- ", p.x, p.y);
                p = parent[p.x][p.y];
            }
            printf("(%d,%d)\n", start.x, start.y);
            return;
        }

        // Explore all possible movements
        for (int i = 0; i < 4; i++) {
            int newX = current.x + dx[i];
            int newY = current.y + dy[i];

            if (isValid(newX, newY, visited)) {
                visited[newX][newY] = true;
                parent[newX][newY] = current; // Keeping track of the parent
                enqueue(&q, (Point){newX, newY});
            }
        }
    }

    printf("No path found from (%d,%d) to (%d,%d)\n", start.x, start.y, end.x, end.y);
}

int main() {
    Point start = {0, 0};  // Starting point
    Point end = {4, 4};    // Destination point
    
    printf("Maze (0 = free, 1 = obstacle):\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }

    findPath(start, end);
    
    return 0;
}