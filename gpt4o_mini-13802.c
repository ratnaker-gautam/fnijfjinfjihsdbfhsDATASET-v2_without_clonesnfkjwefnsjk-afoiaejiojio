//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_QUEUE_SIZE 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point points[MAX_QUEUE_SIZE];
    int front;
    int rear;
} Queue;

typedef struct {
    int grid[HEIGHT][WIDTH];
    bool visited[HEIGHT][WIDTH];
    Point parent[HEIGHT][WIDTH];
    int dir[4][2];
} Maze;

void initMaze(Maze *maze) {
    // Initialize the grid with walls (1) and paths (0)
    int init_grid[HEIGHT][WIDTH] = {
        {0, 1, 0, 0, 0, 1, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 1, 0, 1, 0, 1},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {0, 1, 1, 1, 1, 1, 1, 1, 2, 0}
    };
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze->grid[i][j] = init_grid[i][j];
            maze->visited[i][j] = false;
            maze->parent[i][j] = (Point){-1, -1};
        }
    }

    // Directions for movement: Up, Right, Down, Left
    maze->dir[0][0] = -1; maze->dir[0][1] = 0; // Up
    maze->dir[1][0] = 0; maze->dir[1][1] = 1; // Right
    maze->dir[2][0] = 1; maze->dir[2][1] = 0; // Down
    maze->dir[3][0] = 0; maze->dir[3][1] = -1; // Left
}

void enqueue(Queue *queue, Point point) {
    if ((queue->rear + 1) % MAX_QUEUE_SIZE != queue->front) {
        queue->points[queue->rear] = point;
        queue->rear = (queue->rear + 1) % MAX_QUEUE_SIZE;
    }
}

Point dequeue(Queue *queue) {
    Point point = queue->points[queue->front];
    queue->front = (queue->front + 1) % MAX_QUEUE_SIZE;
    return point;
}

bool isEmpty(Queue *queue) {
    return queue->front == queue->rear;
}

bool bfs(Maze *maze, Point start, Point goal) {
    Queue queue = {{0}, 0, 0};
    enqueue(&queue, start);
    maze->visited[start.y][start.x] = true;

    while (!isEmpty(&queue)) {
        Point current = dequeue(&queue);

        // Check if we reached the goal
        if (current.x == goal.x && current.y == goal.y) {
            Point temp = current;
            while (temp.x != -1 && temp.y != -1) {
                maze->grid[temp.y][temp.x] = 3; // Mark the path
                temp = maze->parent[temp.y][temp.x];
            }
            return true;
        }

        // Explore the neighbors
        for (int i = 0; i < 4; i++) {
            int newX = current.x + maze->dir[i][0];
            int newY = current.y + maze->dir[i][1];

            if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT &&
                maze->grid[newY][newX] != 1 && !maze->visited[newY][newX]) {
                maze->visited[newY][newX] = true;
                maze->parent[newY][newX] = current;
                enqueue(&queue, (Point){newX, newY});
            }
        }
    }
    return false; // No path found
}

void printMaze(Maze *maze) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze->grid[i][j] == 1)
                printf("# ");
            else if (maze->grid[i][j] == 2)
                printf("E "); // End point
            else if (maze->grid[i][j] == 3)
                printf(". "); // Path
            else
                printf("  "); // Empty space
        }
        printf("\n");
    }
}

int main() {
    Maze maze;
    initMaze(&maze);
    Point start = {0, 0}; // Starting Point
    Point goal = {8, 9};  // Ending Point

    printf("Beginning the epic BFS pathfinding adventure!\n");
    printMaze(&maze);
    printf("\nFinding path...\n");

    if (bfs(&maze, start, goal)) {
        printf("Path found!\n");
    } else {
        printf("No path found!\n");
    }

    printMaze(&maze);
    return 0;
}