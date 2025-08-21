//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 10
#define PATH ' '
#define WALL '#'
#define START 'S'
#define END 'E'

void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]);
int solveMaze(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y);
int isSafe(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y);
void markPath(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y, char marker);
void unmarkPath(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y);

char maze[MAZE_SIZE][MAZE_SIZE] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', 'S', ' ', ' ', '#', ' ', ' ', ' ', 'E', '#'},
    {'#', '#', '#', ' ', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', ' ', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', '#', '#', ' ', '#', ' ', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

int main() {
    printf("Maze:\n");
    printMaze(maze);
    if (solveMaze(maze, 1, 1)) {
        printf("Path found:\n");
        printMaze(maze);
    } else {
        printf("No path found.\n");
    }
    return 0;
}

void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int solveMaze(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y) {
    if (maze[x][y] == END) {
        return 1; // Path found
    }
    
    if (isSafe(maze, x, y)) {
        markPath(maze, x, y, '.'); // Mark as part of the path
        
        // Explore neighbors: down, up, right, left
        if (solveMaze(maze, x + 1, y) || 
            solveMaze(maze, x - 1, y) || 
            solveMaze(maze, x, y + 1) || 
            solveMaze(maze, x, y - 1)) {
            return 1; // Path found through recursive call
        }

        unmarkPath(maze, x, y); // Backtrack if not a valid path
    }
    return 0; // No path found
}

int isSafe(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y) {
    return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && (maze[x][y] == PATH || maze[x][y] == END));
}

void markPath(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y, char marker) {
    maze[x][y] = marker;
}

void unmarkPath(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y) {
    if (maze[x][y] == '.') {
        maze[x][y] = PATH; // Restore marked path to empty space
    }
}