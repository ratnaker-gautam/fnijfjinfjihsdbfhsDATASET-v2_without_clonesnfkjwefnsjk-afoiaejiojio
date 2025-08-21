//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10
#define M 10

// Directions for moving in the maze
int rowNum[] = {-1, 1, 0, 0}; 
int colNum[] = {0, 0, -1, 1}; 

// Maze representation
char maze[N][M] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', '#', ' ', '#', ' ', ' ', '#'},
    {'#', '#', '#', ' ', '#', ' ', '#', ' ', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', ' ', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', '#', ' ', ' ', '#', '#'},
    {'#', '#', '#', '#', ' ', '#', '#', ' ', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', ' ', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

void printMaze(char maze[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(int x, int y) {
    return (x >= 0) && (x < N) && (y >= 0) && (y < M) && (maze[x][y] == ' ');
}

bool findPath(int x, int y, int destX, int destY) {
    // If reached destination
    if (x == destX && y == destY) {
        return true;
    }

    // Mark the cell as visited
    maze[x][y] = '.';

    // Try all 4 directions
    for (int dir = 0; dir < 4; dir++) {
        int newX = x + rowNum[dir];
        int newY = y + colNum[dir];

        if (isSafe(newX, newY) && findPath(newX, newY, destX, destY)) {
            return true;
        }
    }

    // Unmark if no path is found
    maze[x][y] = ' ';
    return false;
}

int main() {
    int startX = 1, startY = 1; // Starting point
    int destX = 7, destY = 8;   // Destination point

    printf("Original Maze:\n");
    printMaze(maze);

    // Finding the path
    if (findPath(startX, startY, destX, destY)) {
        printf("\nPath found!\n");
        printMaze(maze);
    } else {
        printf("\nNo path found!\n");
    }

    return 0;
}