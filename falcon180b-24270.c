//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11

// Function to generate random maze
void generateMaze(char maze[HEIGHT][WIDTH]) {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = '.';
    maze[HEIGHT - 1][WIDTH - 1] = 'E';
}

// Function to print maze
void printMaze(char maze[HEIGHT][WIDTH]) {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

// Function to find path using depth-first search algorithm
void dfs(char maze[HEIGHT][WIDTH], int x, int y, int path[HEIGHT][WIDTH]) {
    path[y][x] = 1;

    if (y > 0 && maze[y - 1][x] == '.') {
        dfs(maze, x, y - 1, path);
    }

    if (x < WIDTH - 1 && maze[y][x + 1] == '.') {
        dfs(maze, x + 1, y, path);
    }

    if (y < HEIGHT - 1 && maze[y + 1][x] == '.') {
        dfs(maze, x, y + 1, path);
    }

    if (x > 0 && maze[y][x - 1] == '.') {
        dfs(maze, x - 1, y, path);
    }
}

// Function to print path
void printPath(char path[HEIGHT][WIDTH]) {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (path[y][x] == 1) {
                printf("*");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    generateMaze(maze);

    char path[HEIGHT][WIDTH];
    memset(path, 0, sizeof(path));

    dfs(maze, 0, 0, path);

    printMaze(maze);
    printf("\n");
    printPath(path);

    return 0;
}