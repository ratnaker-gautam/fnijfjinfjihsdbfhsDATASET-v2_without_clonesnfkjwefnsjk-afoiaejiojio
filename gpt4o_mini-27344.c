//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze
#define PATH ' '
#define WALL '#'
#define START 'S'
#define END 'E'

// A structure to track the coordinates
typedef struct {
    int x, y;
} Point;

// Define the maze
char maze[N][N] = {
    {START, WALL, PATH, PATH, PATH},
    {PATH, WALL, PATH, WALL, WALL},
    {PATH, PATH, PATH, WALL, END},
    {WALL, WALL, PATH, PATH, PATH},
    {PATH, PATH, WALL, WALL, WALL}
};

// Function to display the maze
void displayMaze() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Recursive function to find the path
int findPath(Point current, Point end) {
    // Base case: if current position is out of bounds
    if (current.x < 0 || current.x >= N || current.y < 0 || current.y >= N) {
        return 0; // Out of bounds
    }
    // If it's a wall or already visited, return failure
    if (maze[current.x][current.y] == WALL || maze[current.x][current.y] == '.') {
        return 0; // Hit wall or already visited
    }
    // If we reach the end
    if (current.x == end.x && current.y == end.y) {
        return 1; // Found a path
    }
    
    // Mark the cell as visited
    maze[current.x][current.y] = '.';

    // Explore adjacent cells (up, down, left, right)
    Point next;

    // Move down
    next.x = current.x + 1;
    next.y = current.y;
    if (findPath(next, end)) {
        return 1;
    }

    // Move up
    next.x = current.x - 1;
    next.y = current.y;
    if (findPath(next, end)) {
        return 1;
    }

    // Move right
    next.x = current.x;
    next.y = current.y + 1;
    if (findPath(next, end)) {
        return 1;
    }

    // Move left
    next.x = current.x;
    next.y = current.y - 1;
    if (findPath(next, end)) {
        return 1;
    }

    // Unmark the cell (backtrack)
    maze[current.x][current.y] = PATH;
    return 0; // No path found from this cell
}

// Main function
int main() {
    Point start = {0, 0}; // Start coordinates
    Point end = {2, 4};   // End coordinates

    printf("Original Maze:\n");
    displayMaze();

    if (findPath(start, end)) {
        printf("Path found:\n");
    } else {
        printf("No path found.\n");
    }
    
    // Display the maze with the path marked
    displayMaze();

    return 0;
}