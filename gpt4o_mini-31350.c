//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10 // Size of the maze (N x N)
#define WALL '0' // Represents a wall
#define PATH '1' // Represents a path
#define VISITED '.' // Represents a visited path
#define START 'S' // Starting point
#define END 'E' // End point

// Prototypes for the maze navigation functions
bool findPath(char maze[N][N], int x, int y);
void printMaze(char maze[N][N]);
void initializeMaze(char maze[N][N]);

// This will tickle your funny bone while we navigate through this maze
int main() {
    char maze[N][N];

    // Initialize the maze with our wacky layout
    initializeMaze(maze);

    printf("Welcome to the Great Maze Adventure!\n");
    printf("With your help, our hero can escape!\n\n");

    // Display the original maze
    printMaze(maze);

    // Start the adventure at (0, 0), pulling out an imaginary compass...
    if (findPath(maze, 0, 0)) {
        printf("Hooray! Our hero has escaped the maze! 🎉🎉🎉\n");
    } else {
        printf("Alas! The hero is lost forever, perhaps in the void of indecisiveness. 😱\n");
    }

    return 0;
}

// Initialize the maze with walls and paths
void initializeMaze(char maze[N][N]) {
    char temp[N][N] = {
        {'S', '1', '0', '0', '1', '1', '0', 'E', '1', '1'},
        {'1', '1', '1', '0', '1', '0', '1', '1', '1', '1'},
        {'0', '0', '1', '0', '0', '0', '0', '0', '0', '1'},
        {'1', '1', '1', '1', '0', '1', '1', '0', '1', '0'},
        {'1', '0', '0', '1', '0', '0', '0', '1', '1', '1'},
        {'1', '0', '1', '1', '1', '0', '1', '0', '0', '1'},
        {'1', '0', '1', '0', '0', '0', '1', '1', '0', '1'},
        {'1', '0', '0', '0', '1', '1', '1', '1', '0', '1'},
        {'1', '1', '1', '1', '1', '0', '1', '0', '0', '1'},
        {'0', '0', '0', '0', '0', '0', '1', '1', '1', '1'}
    };
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j] = temp[i][j];
        }
    }
}

// Function to print the maze
void printMaze(char maze[N][N]) {
    printf("🌟 Here's how the maze looks like:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to find the path using recursion
bool findPath(char maze[N][N], int x, int y) {
    // Check boundaries and for walls
    if (x < 0 || y < 0 || x >= N || y >= N || maze[x][y] == WALL || maze[x][y] == VISITED) {
        printf("⛔️ Oops! You've hit a wall or gone off the grid. Rethink your strategy.\n");
        return false;
    }

    // If found the end point
    if (maze[x][y] == END) {
        printf("🏁 Bravo! You arrived at the finish line! 🎊\n");
        return true;
    }

    // Mark the current cell as visited
    maze[x][y] = VISITED;

    // Those fancy next moves like an adventurous squirrel up a tree!
    printf("🐿️ Venturing to (%d, %d)\n", x, y);
    
    // Move in directions: right, down, left, up
    if (findPath(maze, x, y + 1)) return true; // Right
    if (findPath(maze, x + 1, y)) return true; // Down
    if (findPath(maze, x, y - 1)) return true; // Left
    if (findPath(maze, x - 1, y)) return true; // Up

    // Unmark this cell if none of the paths worked – our hero is a world-class backtracker!
    maze[x][y] = PATH; 
    printf("🔙 Backtracking from (%d, %d). Let’s try a different route.\n", x, y);

    return false; // No path found
}