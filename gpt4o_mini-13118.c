//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5

// To express the love for exploration
void printMaze(char maze[N][N]) {
    printf("Here lies our labyrinth of love:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Check if the position is valid for our tale
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// The journey of finding the path
bool findPath(int maze[N][N], int x, int y, int sol[N][N]) {
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return true; // Found the path
    }

    if (isSafe(maze, x, y)) {
        sol[x][y] = 1; // Mark the current cell as part of the solution

        // Move forward in the romance of the maze
        if (findPath(maze, x + 1, y, sol)) {
            return true; // But, oh the heart wants what it wants
        }
        
        if (findPath(maze, x, y + 1, sol)) {
            return true; // A right turn towards unwavering love
        }

        // Backtrack, our love might need to wander to find its way
        sol[x][y] = 0; 
    }
    
    return false; // No further path forward
}

// Tenderly print the solved maze
void printSolution(int sol[N][N]) {
    printf("Our love, paved with the path through the maze:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", sol[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // The maze of our hearts: 1 is a path, 0 is a wall
    int maze[N][N] = {
        {1, 0, 0, 0, 0},
        {1, 1, 0, 1, 0},
        {0, 1, 0, 1, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 1}
    };

    char visualMaze[N][N] = {
        {'❤', ' ', ' ', ' ', ' '},
        {'❤', '❤', ' ', '❤', ' '},
        {' ', '❤', ' ', '❤', ' '},
        {' ', '❤', '❤', '❤', ' '},
        {' ', ' ', ' ', ' ', '❤'}
    };
    
    int sol[N][N] = { {0} };

    printf("Beloved, witness the maze that holds our fate:\n");
    printMaze(visualMaze);

    if (findPath(maze, 0, 0, sol)) {
        printSolution(sol); // Reveal the path of our journey
    } else {
        printf("Alas, dear heart! No path exists for our love within this maze.\n");
    }
    
    return 0;
}