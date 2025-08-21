//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define GRID_SIZE 10
#define OBSTACLE '*'
#define PATH ' '
#define START 'S'
#define END 'E'

typedef struct {
    int x;
    int y;
} Coordinates;

typedef struct {
    Coordinates *data;
    int front;
    int rear;
    int maxSize;
} Queue;

Queue *createQueue(int size) {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    q->maxSize = size;
    q->front = 0;
    q->rear = 0;
    q->data = (Coordinates *)malloc(sizeof(Coordinates) * size);
    return q;
}

bool isFull(Queue *q) {
    return (q->rear + 1) % q->maxSize == q->front;
}

bool isEmpty(Queue *q) {
    return q->front == q->rear;
}

void enqueue(Queue *q, Coordinates coord) {
    if (!isFull(q)) {
        q->data[q->rear] = coord;
        q->rear = (q->rear + 1) % q->maxSize;
    }
}

Coordinates dequeue(Queue *q) {
    if (!isEmpty(q)) {
        Coordinates coord = q->data[q->front];
        q->front = (q->front + 1) % q->maxSize;
        return coord;
    }
    Coordinates nullCoord = { -1, -1 };
    return nullCoord;
}

bool isValidMove(int x, int y, char grid[GRID_SIZE][GRID_SIZE]) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && grid[x][y] != OBSTACLE);
}

void printGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void pathfinding(char grid[GRID_SIZE][GRID_SIZE], Coordinates start, Coordinates end) {
    Queue *q = createQueue(GRID_SIZE * GRID_SIZE);
    bool visited[GRID_SIZE][GRID_SIZE] = { false };
    Coordinates directions[4] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };

    enqueue(q, start);
    visited[start.x][start.y] = true;

    while (!isEmpty(q)) {
        Coordinates current = dequeue(q);
        
        if (current.x == end.x && current.y == end.y) {
            printf("Path found!\n");
            return;
        }

        for (int i = 0; i < 4; i++) {
            int newX = current.x + directions[i].x;
            int newY = current.y + directions[i].y;

            if (isValidMove(newX, newY, grid) && !visited[newX][newY]) {
                visited[newX][newY] = true;
                enqueue(q, (Coordinates) { newX, newY });
                grid[newX][newY] = '.'; // Marking the path
            }
        }
    }
    printf("No path found.\n");
    
    free(q->data);
    free(q);
}

int main() {
    char grid[GRID_SIZE][GRID_SIZE] = {
        { 'S', ' ', ' ', '*', ' ', ' ', ' ', ' ', ' ', 'E' },
        { ' ', '*', ' ', '*', ' ', '*', '*', '*', '*', ' ' },
        { ' ', '*', ' ', ' ', ' ', ' ', ' ', ' ', '*', ' ' },
        { ' ', ' ', '*', '*', '*', '*', '*', ' ', ' ', ' ' },
        { '*', ' ', ' ', ' ', '*', ' ', '*', '*', '*', ' ' },
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
        { ' ', '*', '*', ' ', '*', '*', '*', '*', '*', ' ' },
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
        { '*', '*', '*', '*', '*', '*', '*', '*', '*', '*' },
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' }
    };
    
    Coordinates start = { 0, 0 };
    Coordinates end = { 0, 9 };

    printf("Initial Grid:\n");
    printGrid(grid);
    
    pathfinding(grid, start, end);

    printf("\nFinal Grid:\n");
    printGrid(grid);
    
    return 0;
}