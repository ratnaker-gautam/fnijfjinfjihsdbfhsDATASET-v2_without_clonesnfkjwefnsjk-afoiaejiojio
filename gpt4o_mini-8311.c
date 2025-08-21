//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define N 5 // The size of the maze
#define WALL 'X'
#define PATH ' '
#define VISITED 'V'

// Function prototypes
void printMaze(char maze[N][N]);
int findPath(char maze[N][N], int x, int y);
void sillyIntro();

int main() {
    // Welcome to the Maze of Madness!
    sillyIntro();

    // Create a funny little maze
    char maze[N][N] = {
        {WALL, WALL, WALL, WALL, WALL},
        {WALL, PATH, WALL, PATH, WALL},
        {WALL, PATH, WALL, PATH, WALL},
        {WALL, PATH, PATH, PATH, WALL},
        {WALL, WALL, WALL, WALL, WALL}
    };

    printf("Here is the Maze of Madness:\n");
    printMaze(maze);

    // Start finding the path at (1, 1)
    if (findPath(maze, 1, 1)) {
        printf("\nYeap! A path to freedom has been found!\n");
    } else {
        printf("\nOops! No freedom for you today!\n");
    }

    return 0;
}

// Funny maze printing function
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// The insanity unfolds here, as we try to find a way out
int findPath(char maze[N][N], int x, int y) {
    // Check for boundaries and wall collisions
    if (x < 0 || y < 0 || x >= N || y >= N || maze[x][y] != PATH) {
        return 0; // Collision crash sounds! (it's a wall, or out of bounds)
    }

    if (x == N - 2 && y == N - 2) { // Exit found
        printf("Found the exit! I can taste the fresh pizza now! 🍕\n");
        return 1;
    }

    // Mark the spot as visited (Before it gets too crowded)
    maze[x][y] = VISITED; 

    // Move in all directions and see where the adventure leads!
    printf("Adventuring to (%d, %d)...\n", x, y);
    
    if (findPath(maze, x + 1, y) || // Downwards
        findPath(maze, x, y + 1) || // Right
        findPath(maze, x - 1, y) || // Upwards
        findPath(maze, x, y - 1)) { // Left
        return 1; // A winning combination found!
    }

    // If no path found, backtrack and leave a "ghost" for future explorers
    printf("Backtracking from (%d, %d)... I think I need snacks instead!\n", x, y);
    maze[x][y] = PATH; 
    return 0;
}

// Silly introduction function
void sillyIntro() {
    printf("Welcome to the Maze of Madness!\n");
    printf("Where walls are just suggestions and paths are for dreamers!\n");
    printf("Today, you'll embark on a journey to save your snacks from the clutches of the unknown! 🥪\n");
    printf("Remember, every corner may lead to glory or, well, more walls.\n");
}