//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11

// Function to generate a random maze
void generate_maze(char maze[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            maze[y][x] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = '.';
    maze[HEIGHT - 1][WIDTH - 1] = 'E';
}

// Function to print the maze
void print_maze(const char maze[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

// Function to find the path from start to end using depth-first search algorithm
void dfs(char maze[HEIGHT][WIDTH], int x, int y) {
    static int count = 0;
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    if (maze[y][x] == 'E') {
        printf("Path found! Steps: %d\n", ++count);
        return;
    }

    if (maze[y][x] == '#')
        return;

    maze[y][x] = '#';

    int i;
    for (i = 0; i < 4; ++i) {
        int newX = x + dx[i];
        int newY = y + dy[i];

        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && maze[newY][newX] == '.') {
            dfs(maze, newX, newY);
        }
    }
}

// Main function
int main() {
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    generate_maze(maze);

    printf("Maze generated:\n");
    print_maze(maze);

    int x = 0, y = 0;
    while (maze[y][x]!= '.') {
        ++y;
    }
    x = y;

    dfs(maze, x, y);

    return 0;
}