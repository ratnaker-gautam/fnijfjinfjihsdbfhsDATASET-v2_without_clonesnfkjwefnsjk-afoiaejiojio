//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Directions for moving up, down, left, and right
int dir[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {' ', '#', '#', '#', '#', '#', '#', '#', '#', 'E'},
    {' ', '#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' '},
    {' ', '#', ' ', '#', '#', '#', ' ', '#', '#', '#'},
    {' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#', ' '},
    {' ', '#', '#', '#', '#', ' ', '#', '#', '#', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'S', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
};

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point* points;
    int size;
    int capacity;
} queue;

void initQueue(queue* q, int capacity) {
    q->points = (point*)malloc(sizeof(point) * capacity);
    q->size = 0;
    q->capacity = capacity;
}

void enqueue(queue* q, point p) {
    if (q->size < q->capacity) {
        q->points[q->size++] = p;
    }
}

point dequeue(queue* q) {
    point p = q->points[0];
    for (int i = 1; i < q->size; i++) {
        q->points[i - 1] = q->points[i];
    }
    q->size--;
    return p;
}

bool isInsideMaze(int x, int y) {
    return x >= 0 && x < MAZE_HEIGHT && y >= 0 && y < MAZE_WIDTH;
}

bool isTraversable(int x, int y) {
    return maze[x][y] == ' ' || maze[x][y] == 'E';
}

void printMaze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

void freeQueue(queue* q) {
    free(q->points);
}

bool bfs(point start, point end) {
    queue q;
    initQueue(&q, MAZE_WIDTH * MAZE_HEIGHT);
    bool visited[MAZE_HEIGHT][MAZE_WIDTH] = {false};
    
    enqueue(&q, start);
    visited[start.x][start.y] = true;

    while (q.size > 0) {
        point current = dequeue(&q);

        if (current.x == end.x && current.y == end.y) {
            printf("Path found!\n");
            freeQueue(&q);
            return true;
        }

        for (int i = 0; i < 4; i++) {
            int newX = current.x + dir[i][0];
            int newY = current.y + dir[i][1];

            if (isInsideMaze(newX, newY) && isTraversable(newX, newY) && !visited[newX][newY]) {
                visited[newX][newY] = true;
                enqueue(&q, (point){newX, newY});
            }
        }
    }

    freeQueue(&q);
    printf("No path found!\n");
    return false;
}

int main() {
    point start, end;

    // Locate start and end positions
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (maze[i][j] == 'S') {
                start = (point){i, j};
            } else if (maze[i][j] == 'E') {
                end = (point){i, j};
            }
        }
    }

    printf("Maze:\n");
    printMaze();
    
    bfs(start, end);

    return 0;
}