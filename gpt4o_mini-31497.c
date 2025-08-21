//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

// Define the maze characters
#define PATH ' '
#define WALL '#'
#define START 'S'
#define END 'E'
#define VISITED '.'

// Function to print the maze
void printMaze(char maze[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a position is valid for exploration
int isValid(int x, int y, int rows, int cols, char maze[MAX][MAX]) {
    return (x >= 0 && x < rows && y >= 0 && y < cols && (maze[x][y] == PATH || maze[x][y] == END));
}

// Recursive function to find the path
int findPath(char maze[MAX][MAX], int x, int y, int rows, int cols) {
    if (maze[x][y] == END) {
        return 1; // Path found
    }

    // Mark the current position as visited
    maze[x][y] = VISITED;

    // Explore all directions (right, down, left, up)
    if (isValid(x, y + 1, rows, cols, maze) && findPath(maze, x, y + 1, rows, cols)) return 1;
    if (isValid(x + 1, y, rows, cols, maze) && findPath(maze, x + 1, y, rows, cols)) return 1;
    if (isValid(x, y - 1, rows, cols, maze) && findPath(maze, x, y - 1, rows, cols)) return 1;
    if (isValid(x - 1, y, rows, cols, maze) && findPath(maze, x - 1, y, rows, cols)) return 1;

    // Unmark as visited (backtrack)
    maze[x][y] = PATH;
    return 0; // No path found
}

// Function to find start position in the maze
int getStartPosition(char maze[MAX][MAX], int rows, int cols, int *startX, int *startY) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == START) {
                *startX = i;
                *startY = j;
                return 1; // Start position found
            }
        }
    }
    return 0; // Start position not found
}

int main() {
    char maze[MAX][MAX] = {
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
        {'#', 'S', ' ', '#', ' ', ' ', ' ', '#', 'E', '#'},
        {'#', ' ', ' ', '#', ' ', '#', ' ', ' ', '#', '#'},
        {'#', '#', '#', '#', ' ', '#', '#', '#', '#', '#'},
        {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    };

    int rows = 6, cols = 10;
    int startX, startY;

    printf("Original Maze:\n");
    printMaze(maze, rows, cols);

    if (getStartPosition(maze, rows, cols, &startX, &startY)) {
        printf("\nStarting the path finding from (%d, %d)\n", startX, startY);

        if (findPath(maze, startX, startY, rows, cols)) {
            printf("Path to the endpoint 'E' found! The maze after finding the path:\n");
        } else {
            printf("No path to the endpoint 'E' found.\n");
            return 0;
        }
    } else {
        printf("Start position 'S' not found in the maze.\n");
        return 0;
    }

    // Print the modified maze
    printMaze(maze, rows, cols);
    return 0;
}