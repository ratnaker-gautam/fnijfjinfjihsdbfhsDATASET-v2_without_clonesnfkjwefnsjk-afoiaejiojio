//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_QUEUE_SIZE 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point points[MAX_QUEUE_SIZE];
    int front;
    int rear;
} Queue;

int grid[HEIGHT][WIDTH];
bool visited[HEIGHT][WIDTH];
Point parent[HEIGHT][WIDTH];
Queue queue;
Point start, end;

pthread_mutex_t mutex;

void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0; // 0 represents an open cell
            visited[i][j] = false;
            parent[i][j] = (Point){-1, -1};
        }
    }
    // Add some walls (1 represents a wall)
    grid[2][3] = grid[2][4] = grid[2][5] = 1;
    grid[4][3] = grid[5][3] = 1;
    grid[6][3] = grid[6][4] = grid[6][5] = 1;
}

void enqueue(Point p) {
    if ((queue.rear + 1) % MAX_QUEUE_SIZE != queue.front) { // Make sure the queue is not full
        queue.points[queue.rear] = p;
        queue.rear = (queue.rear + 1) % MAX_QUEUE_SIZE;
    }
}

Point dequeue() {
    if (queue.front != queue.rear) {
        Point p = queue.points[queue.front];
        queue.front = (queue.front + 1) % MAX_QUEUE_SIZE;
        return p;
    }
    return (Point){-1, -1}; // Return an invalid point if queue is empty
}

bool isValid(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] == 0 && !visited[y][x]);
}

void* bfs(void* arg) {
    enqueue(start);
    visited[start.y][start.x] = true;

    while (queue.front != queue.rear) {
        Point current = dequeue();
        printf("Exploring: (%d, %d)\n", current.x, current.y);
        sleep(1); // Simulating a delay for asynchronous behavior

        if (current.x == end.x && current.y == end.y) {
            printf("Reached the destination (%d, %d)\n", current.x, current.y);
            break;
        }

        // Check all 4 possible directions
        Point directions[] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        for (int i = 0; i < 4; i++) {
            int newX = current.x + directions[i].x;
            int newY = current.y + directions[i].y;

            if (isValid(newX, newY)) {
                visited[newY][newX] = true;
                parent[newY][newX] = current;
                enqueue((Point){newX, newY});
            }
        }
    }
    return NULL;
}

void printPath() {
    Point p = end;
    printf("Path: ");
    while (p.x != -1 && p.y != -1) {
        printf("(%d, %d) ", p.x, p.y);
        p = parent[p.y][p.x];
    }
    printf("\n");
}

int main() {
    initGrid();
    queue.front = queue.rear = 0;

    // Define start and end points
    start = (Point){0, 0};
    end = (Point){9, 9};

    pthread_t bfs_thread;
    pthread_create(&bfs_thread, NULL, bfs, NULL);
    pthread_join(bfs_thread, NULL);

    printPath();

    return 0;
}