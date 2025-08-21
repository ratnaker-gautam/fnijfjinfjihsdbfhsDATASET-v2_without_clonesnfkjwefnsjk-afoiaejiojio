//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point points[MAX * MAX];
    int front, rear;
} Queue;

typedef struct {
    int grid[MAX][MAX];
    bool visited[MAX][MAX];
    int rows, cols;
} Maze;

Queue queue;
Maze maze;

void initQueue() {
    queue.front = 0;
    queue.rear = -1;
}

bool isQueueEmpty() {
    return queue.front > queue.rear;
}

void enqueue(Point point) {
    if (queue.rear < MAX * MAX - 1) {
        queue.points[++queue.rear] = point;
    }
}

Point dequeue() {
    return queue.points[queue.front++];
}

bool isInsideMaze(int x, int y) {
    return (x >= 0 && x < maze.rows && y >= 0 && y < maze.cols);
}

bool isPath(int x, int y) {
    return (maze.grid[x][y] == 0 && !maze.visited[x][y]);
}

void traverseMaze(Point start, Point end) {
    Point directions[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    enqueue(start);
    maze.visited[start.x][start.y] = true;

    while (!isQueueEmpty()) {
        Point current = dequeue();
        
        if (current.x == end.x && current.y == end.y) {
            printf("Path found to (%d, %d)\n", current.x, current.y);
            return;
        }
        
        for (int i = 0; i < 4; i++) {
            Point next;
            next.x = current.x + directions[i].x;
            next.y = current.y + directions[i].y;

            if (isInsideMaze(next.x, next.y) && isPath(next.x, next.y)) {
                enqueue(next);
                maze.visited[next.x][next.y] = true;
            }
        }
    }
    printf("No path found to (%d, %d)\n", end.x, end.y);
}

void printMaze() {
    for (int i = 0; i < maze.rows; i++) {
        for (int j = 0; j < maze.cols; j++) {
            if (maze.visited[i][j]) {
                printf(". ");
            } else if (maze.grid[i][j] == 1) {
                printf("# ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void setupMaze() {
    maze.rows = 5;
    maze.cols = 6;
    int tempMaze[5][6] = {
        {0, 1, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 0},
        {0, 0, 0, 1, 0, 0},
        {1, 1, 0, 1, 1, 1},
        {0, 0, 0, 0, 0, 0}
    };

    for (int i = 0; i < maze.rows; i++) {
        for (int j = 0; j < maze.cols; j++) {
            maze.grid[i][j] = tempMaze[i][j];
            maze.visited[i][j] = false;
        }
    }
}

int main() {
    setupMaze();
    
    Point start = {0, 0};
    Point end = {4, 5};

    printf("Initial Maze:\n");
    printMaze();

    printf("Finding path from (%d, %d) to (%d, %d)...\n", start.x, start.y, end.x, end.y);
    traverseMaze(start, end);

    printf("\nVisited nodes in the maze after pathfinding:\n");
    printMaze();

    return 0;
}