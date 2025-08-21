//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 21
#define HEIGHT 11

// Function to print the maze
void printMaze(char maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to generate a random maze
void generateMaze(char maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = '.';
    maze[HEIGHT - 1][WIDTH - 1] = 'E';
}

// Function to find the path using depth-first search
void dfs(char maze[HEIGHT][WIDTH], int x, int y, char path[HEIGHT][WIDTH]) {
    path[y][x] = '*';

    // Check if we have reached the end
    if (maze[y][x] == 'E') {
        return;
    }

    // Up
    if (y > 0 && maze[y - 1][x] == '.') {
        dfs(maze, x, y - 1, path);
    }

    // Down
    if (y < HEIGHT - 1 && maze[y + 1][x] == '.') {
        dfs(maze, x, y + 1, path);
    }

    // Left
    if (x > 0 && maze[y][x - 1] == '.') {
        dfs(maze, x - 1, y, path);
    }

    // Right
    if (x < WIDTH - 1 && maze[y][x + 1] == '.') {
        dfs(maze, x + 1, y, path);
    }
}

int main() {
    char maze[HEIGHT][WIDTH];
    char path[HEIGHT][WIDTH];

    // Initialize the maze with random walls and start/end points
    generateMaze(maze);

    // Find the path using depth-first search
    dfs(maze, 0, 0, path);

    // Print the maze with the path highlighted
    printf("Maze:\n");
    printMaze(maze);
    printf("\n");

    printf("Path:\n");
    printMaze(path);

    return 0;
}