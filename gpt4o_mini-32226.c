//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>

#define ROW 9
#define COL 10

// Struct to represent a cell in the grid
typedef struct {
    int x, y;
} Cell;

// Queue for BFS
typedef struct {
    Cell cells[ROW * COL];
    int front, rear;
} Queue;

// Directions for movement
const int rowDirs[] = { -1, 1, 0, 0 };
const int colDirs[] = { 0, 0, -1, 1 };

// Function to create an empty queue
void initQueue(Queue* q) {
    q->front = 0;
    q->rear = 0;
}

// Function to add a cell to queue
void enqueue(Queue* q, Cell cell) {
    q->cells[q->rear++] = cell;
}

// Function to remove a cell from queue
Cell dequeue(Queue* q) {
    return q->cells[q->front++];
}

// Function to check if the queue is empty
bool isEmpty(Queue* q) {
    return q->front == q->rear;
}

// Function to check if a cell is valid
bool isValid(int row, int col, int grid[ROW][COL], bool visited[ROW][COL]) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && grid[row][col] == 0 && !visited[row][col]);
}

// BFS function to find the shortest path
void bfs(int grid[ROW][COL], Cell start, Cell end) {
    bool visited[ROW][COL];
    memset(visited, false, sizeof(visited));

    Queue q;
    initQueue(&q);
    
    enqueue(&q, start);
    visited[start.x][start.y] = true;

    int parent[ROW][COL][2]; 
    memset(parent, -1, sizeof(parent));
    
    while (!isEmpty(&q)) {
        Cell current = dequeue(&q);

        if (current.x == end.x && current.y == end.y) {
            printf("Path found!\n");
            Cell path = end;
            while (path.x != -1 && path.y != -1) {
                printf(" -> (%d, %d)", path.x, path.y);
                path.x = parent[path.x][path.y][0];
                path.y = parent[path.x][path.y][1];
            }
            printf(" -> (%d, %d)\n", start.x, start.y);
            return;
        }

        for (int i = 0; i < 4; i++) {
            int newRow = current.x + rowDirs[i];
            int newCol = current.y + colDirs[i];

            if (isValid(newRow, newCol, grid, visited)) {
                visited[newRow][newCol] = true;
                enqueue(&q, (Cell){newRow, newCol});
                parent[newRow][newCol][0] = current.x;
                parent[newRow][newCol][1] = current.y;
            }
        }
    }
    printf("No path found!\n");
}

// Function to initialize a grid with obstacles
void initializeGrid(int grid[ROW][COL]) {
    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++)
            grid[i][j] = 0; // 0 represents open path

    // Creating obstacles
    grid[1][2] = 1;
    grid[1][3] = 1;
    grid[2][3] = 1;
    grid[3][4] = 1;
    grid[6][7] = 1;
    grid[7][4] = 1;
}

// Function to print the grid
void printGrid(int grid[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (grid[i][j] == 1) {
                printf(" * ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

int main() {
    int grid[ROW][COL];
    initializeGrid(grid);

    printf("Grid (0: path, 1: obstacle):\n");
    printGrid(grid);

    Cell start = {0, 0}; // Starting point
    Cell end = {8, 9};   // Ending point

    printf("Finding path from (%d, %d) to (%d, %d):\n", start.x, start.y, end.x, end.y);
    bfs(grid, start, end);

    return 0;
}