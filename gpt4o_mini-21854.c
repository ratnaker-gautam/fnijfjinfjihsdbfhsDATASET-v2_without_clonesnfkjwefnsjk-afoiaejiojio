//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_QUEUE_SIZE 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point points[MAX_QUEUE_SIZE];
    int front, rear;
} Queue;

typedef struct {
    int grid[HEIGHT][WIDTH];
    Point start;
    Point end;
} Grid;

void initQueue(Queue* q) {
    q->front = 0;
    q->rear = 0;
}

bool isQueueEmpty(Queue* q) {
    return q->front == q->rear;
}

bool enqueue(Queue* q, Point p) {
    if ((q->rear + 1) % MAX_QUEUE_SIZE == q->front) {
        return false;  // Queue is full
    }
    q->points[q->rear] = p;
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    return true;
}

Point dequeue(Queue* q) {
    Point p = q->points[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    return p;
}

bool isValidMove(Grid* grid, int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid->grid[y][x] == 0);
}

void printPath(int path[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (path[i][j] == -1)
                printf(". ");
            else if (path[i][j] == 0)
                printf("# ");
            else
                printf("* ");
        }
        printf("\n");
    }
}

void bfs(Grid* grid) {
    Queue q;
    initQueue(&q);

    int visited[HEIGHT][WIDTH] = {false};
    int path[HEIGHT][WIDTH];
    
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            path[i][j] = -1; // Initialize path with -1

    enqueue(&q, grid->start);
    visited[grid->start.y][grid->start.x] = true;
    path[grid->start.y][grid->start.x] = 0;

    int directions[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};

    while (!isQueueEmpty(&q)) {
        Point current = dequeue(&q);

        if (current.x == grid->end.x && current.y == grid->end.y) {
            printf("Path found:\n");
            printPath(path);
            return;
        }

        for (int i = 0; i < 4; i++) {
            int newX = current.x + directions[i][0];
            int newY = current.y + directions[i][1];

            if (isValidMove(grid, newX, newY) && !visited[newY][newX]) {
                visited[newY][newX] = true;
                path[newY][newX] = path[current.y][current.x] + 1;
                enqueue(&q, (Point){newX, newY});
            }
        }
    }

    printf("No path found.\n");
}

void initializeGrid(Grid* grid) {
    // Initialize grid with 0 (path) and 1 (wall)
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid->grid[i][j] = (rand() % 5 == 0) ? 1 : 0; // 20% chance of being a wall
    
    grid->start = (Point){0, 0};
    grid->end = (Point){WIDTH - 1, HEIGHT - 1};
    grid->grid[0][0] = 0; // Start point must be walkable
    grid->grid[HEIGHT - 1][WIDTH - 1] = 0; // End point must be walkable
}

int main() {
    Grid grid;
    srand(time(NULL));
    initializeGrid(&grid);

    printf("Grid:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid.grid[i][j]);
        }
        printf("\n");
    }

    bfs(&grid);

    return 0;
}