//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define M 5

// Maze representation
int maze[N][M] = {
    { 1, 0, 1, 1, 1 },
    { 1, 0, 1, 0, 1 },
    { 1, 1, 1, 0, 1 },
    { 0, 0, 0, 0, 1 },
    { 1, 1, 1, 1, 1 }
};

// Structure to represent a cell in the maze
typedef struct {
    int x;
    int y;
} Cell;

// Function prototypes
void printMaze();
int isSafe(int x, int y);
int findPath(Cell start, Cell end);
void markPath(Cell stack[], int pathLength);
void initStack(Cell stack[]);
void push(Cell stack[], int *top, Cell value);
Cell pop(Cell stack[], int *top);

// Main function
int main() {
    printf("Maze:\n");
    printMaze();

    Cell start = {0, 0}; // Starting point
    Cell end = {4, 4};   // Ending point

    if (findPath(start, end)) {
        printf("Path found from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
    } else {
        printf("No path exists from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
    }
    
    return 0;
}

// Function to print the maze
void printMaze() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (maze[i][j] == 1) {
                printf(" # "); // Wall
            } else {
                printf(" . "); // Free space
            }
        }
        printf("\n");
    }
}

// Function to check if a cell is valid and free
int isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < M && maze[x][y] == 1);
}

// Function to find the path using DFS
int findPath(Cell start, Cell end) {
    Cell stack[N * M];
    int top = -1;
    initStack(stack);
    
    push(stack, &top, start);
    
    while (top != -1) {
        Cell current = pop(stack, &top);
        
        if (current.x == end.x && current.y == end.y) {
            markPath(stack, top + 1);
            return 1; // Path found
        }
        
        // Explore neighbors (down, up, right, left)
        if (isSafe(current.x + 1, current.y)) {
            maze[current.x + 1][current.y] = 0; // Mark as visited
            push(stack, &top, (Cell){current.x + 1, current.y});
        }
        if (isSafe(current.x - 1, current.y)) {
            maze[current.x - 1][current.y] = 0; // Mark as visited
            push(stack, &top, (Cell){current.x - 1, current.y});
        }
        if (isSafe(current.x, current.y + 1)) {
            maze[current.x][current.y + 1] = 0; // Mark as visited
            push(stack, &top, (Cell){current.x, current.y + 1});
        }
        if (isSafe(current.x, current.y - 1)) {
            maze[current.x][current.y - 1] = 0; // Mark as visited
            push(stack, &top, (Cell){current.x, current.y - 1});
        }
    }
    
    return 0; // No path found
}

// Function to mark the found path on the maze
void markPath(Cell stack[], int pathLength) {
    printf("The path is:\n");
    for (int i = pathLength - 1; i >= 0; i--) {
        printf("(%d, %d) ", stack[i].x, stack[i].y);
        maze[stack[i].x][stack[i].y] = 0; // Mark the path on the maze
    }
    printf("\n");
}

// Initialize the stack
void initStack(Cell stack[]) {
    for (int i = 0; i < N * M; i++) {
        stack[i].x = -1;
        stack[i].y = -1;
    }
}

// Push an element onto the stack
void push(Cell stack[], int *top, Cell value) {
    stack[++(*top)] = value;
}

// Pop an element from the stack
Cell pop(Cell stack[], int *top) {
    return stack[(*top)--];
}