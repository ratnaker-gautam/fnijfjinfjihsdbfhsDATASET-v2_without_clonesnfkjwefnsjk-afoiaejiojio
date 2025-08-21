//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 10

// Directions for moving in the grid
int direction[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

typedef struct {
    int x, y;
} Cell;

typedef struct {
    Cell cells[MAX * MAX];
    int front, rear;
} Queue;

// Function to initialize the queue
void initQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
}

// Function to enqueue an element
void enqueue(Queue *q, Cell item) {
    q->cells[q->rear++] = item;
}

// Function to dequeue an element
Cell dequeue(Queue *q) {
    return q->cells[q->front++];
}

// Function to check if queue is empty
bool isEmpty(Queue *q) {
    return q->front == q->rear;
}

// Function to create a maze with obstacles
void createMaze(int maze[MAX][MAX]) {
    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++)
            maze[i][j] = 0; // 0 means free

    // Create some obstacles
    maze[1][2] = 1;
    maze[2][2] = 1;
    maze[3][2] = 1;
    maze[3][3] = 1;
    maze[2][5] = 1;
    maze[4][5] = 1;
}

// Function for pathfinding using BFS
void bfs(int maze[MAX][MAX], Cell start, Cell end) {
    bool visited[MAX][MAX] = {false};
    Queue q;
    initQueue(&q);

    enqueue(&q, start);
    visited[start.x][start.y] = true;
    
    while (!isEmpty(&q)) {
        Cell current = dequeue(&q);
        if (current.x == end.x && current.y == end.y) {
            printf("Path found!\n");
            return;
        }

        // Explore neighbors
        for (int i = 0; i < 4; i++) {
            int newX = current.x + direction[i][0];
            int newY = current.y + direction[i][1];

            if (newX >= 0 && newX < MAX && newY >= 0 && newY < MAX &&
                maze[newX][newY] == 0 && !visited[newX][newY]) {

                visited[newX][newY] = true;
                enqueue(&q, (Cell){newX, newY});
            }
        }
    }

    printf("No path found!\n");
}

// Function to display the maze
void displayMaze(int maze[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            if (maze[i][j] == 1)
                printf("# "); // obstacle
            else
                printf(". "); // free space
        }
        printf("\n");
    }
}

// Main function to set up the maze and execute BFS
int main() {
    int maze[MAX][MAX];
    Cell start = {0, 0}; // starting point
    Cell end = {4, 9};   // ending point

    createMaze(maze);
    
    printf("Maze configuration:\n");
    displayMaze(maze);

    printf("Starting BFS from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
    bfs(maze, start, end);

    return 0;
}