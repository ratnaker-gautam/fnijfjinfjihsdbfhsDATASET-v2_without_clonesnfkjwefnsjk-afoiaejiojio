//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10  // Grid size
#define OPEN 1   // Site is open
#define BLOCKED 0 // Site is blocked
#define MAX_STACK 100 // Max stack size for DFS (depth-first search)

typedef struct Point {
    int x;
    int y;
} Point;

typedef struct Stack {
    Point points[MAX_STACK];
    int top;
} Stack;

// Function to initialize the stack
void initStack(Stack* stack) {
    stack->top = -1;
}

// Function to push a point onto the stack
void push(Stack* stack, Point point) {
    if (stack->top < MAX_STACK - 1) {
        stack->points[++(stack->top)] = point;
    }
}

// Function to pop a point from the stack
Point pop(Stack* stack) {
    if (stack->top >= 0) {
        return stack->points[(stack->top)--];
    }
    return (Point){-1, -1}; // Return an invalid point if stack is empty
}

// Function to check if the given point is within bounds
int isInBounds(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

// Function to perform DFS and check for percolation
int percolates(int grid[SIZE][SIZE], int visited[SIZE][SIZE]) {
    Stack stack;
    initStack(&stack);

    for (int col = 0; col < SIZE; col++) {
        if (grid[0][col] == OPEN) {
            push(&stack, (Point){0, col});
        }
    }

    while (stack.top != -1) {
        Point p = pop(&stack);
        int x = p.x;
        int y = p.y;

        if (visited[x][y]) continue;
        visited[x][y] = 1;

        if (x == SIZE - 1) return 1; // Reached bottom row

        // Explore neighbors (down, left, right, up)
        Point neighbors[4] = {{x + 1, y}, {x, y - 1}, {x, y + 1}, {x - 1, y}};
        for (int i = 0; i < 4; i++) {
            int nx = neighbors[i].x;
            int ny = neighbors[i].y;

            if (isInBounds(nx, ny) && grid[nx][ny] == OPEN && !visited[nx][ny]) {
                push(&stack, (Point){nx, ny});
            }
        }
    }
    return 0; // Did not reach bottom row
}

// Function to initialize the grid with random open/blocked sites
void initializeGrid(int grid[SIZE][SIZE], int probability) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = (rand() % 100 < probability) ? OPEN : BLOCKED;
        }
    }
}

// Function to display the grid
void displayGrid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    
    int grid[SIZE][SIZE];
    int visited[SIZE][SIZE] = {0};
    int probability = 60; // Set site occupancy probability

    initializeGrid(grid, probability);
    printf("Grid (1=Open, 0=Blocked):\n");
    displayGrid(grid);

    int result = percolates(grid, visited);
    if (result) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}