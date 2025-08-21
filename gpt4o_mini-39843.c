//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: portable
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
    char grid[HEIGHT][WIDTH];
    bool visited[HEIGHT][WIDTH];
    Point parent[HEIGHT][WIDTH]; // To reconstruct path
} Map;

void initQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

bool isEmpty(Queue *q) {
    return (q->front == -1);
}

bool isFull(Queue *q) {
    return (q->rear + 1) % MAX_QUEUE_SIZE == q->front;
}

void enqueue(Queue *q, Point p) {
    if (!isFull(q)) {
        if (q->front == -1) {
            q->front = 0;
        }
        q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
        q->points[q->rear] = p;
    }
}

Point dequeue(Queue *q) {
    Point p = {-1, -1};
    if (!isEmpty(q)) {
        p = q->points[q->front];
        if (q->front == q->rear) {
            q->front = -1; // Queue is empty now
            q->rear = -1;
        } else {
            q->front = (q->front + 1) % MAX_QUEUE_SIZE;
        }
    }
    return p;
}

bool isValidMove(Map *map, int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && !map->visited[y][x] && map->grid[y][x] != '#');
}

void printPath(Map *map, Point start, Point end) {
    Point current = end;
    while (current.x != start.x || current.y != start.y) {
        printf(" %d,%d <- ", current.x, current.y);
        current = map->parent[current.y][current.x];
    }
    printf(" %d,%d\n", start.x, start.y);
}

void bfs(Map *map, Point start, Point end) {
    Queue queue;
    initQueue(&queue);
    
    enqueue(&queue, start);
    map->visited[start.y][start.x] = true;

    while (!isEmpty(&queue)) {
        Point current = dequeue(&queue);

        if (current.x == end.x && current.y == end.y) {
            printPath(map, start, end);
            return;
        }

        // Directions: down, up, right, left
        Point directions[4] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
        for (int i = 0; i < 4; i++) {
            int newX = current.x + directions[i].x;
            int newY = current.y + directions[i].y;
            if (isValidMove(map, newX, newY)) {
                map->visited[newY][newX] = true;
                map->parent[newY][newX] = current;
                Point nextPoint = {newX, newY};
                enqueue(&queue, nextPoint);
            }
        }
    }
    
    printf("Path not found\n");
}

void initializeMap(Map *map) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map->grid[y][x] = '.';
            map->visited[y][x] = false;
            map->parent[y][x] = (Point){-1, -1};
        }
    }
    // Example obstacles
    map->grid[1][2] = '#';
    map->grid[2][2] = '#';
    map->grid[3][2] = '#';
    map->grid[1][5] = '#';
    map->grid[2][5] = '#';
}

void displayMap(Map *map) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", map->grid[y][x]);
        }
        printf("\n");
    }
}

int main() {
    Map map;
    initializeMap(&map);

    printf("Initial Map:\n");
    displayMap(&map);

    Point start = {0, 0}; // Start point top-left corner
    Point end = {9, 9};   // End point bottom-right corner

    printf("\nFinding path from (%d,%d) to (%d,%d)...\n", start.x, start.y, end.x, end.y);
    bfs(&map, start, end);

    return 0;
}