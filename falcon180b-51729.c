//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11

// Function to generate a random maze
void generate_maze(char maze[HEIGHT][WIDTH]) {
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

// Function to print the maze
void print_maze(char maze[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

// Function to solve the maze using depth-first search
void solve_maze(char maze[HEIGHT][WIDTH]) {
    int x = 0, y = 0;
    maze[y][x] = '.';

    while (maze[y][x]!= 'E') {
        int dx, dy;
        if (maze[y][x + 1] == '.') {
            dx = 1;
            dy = 0;
        } else if (maze[y + 1][x] == '.') {
            dx = 0;
            dy = 1;
        } else if (maze[y][x - 1] == '.') {
            dx = -1;
            dy = 0;
        } else if (maze[y - 1][x] == '.') {
            dx = 0;
            dy = -1;
        }

        if (dx!= 0 || dy!= 0) {
            maze[(y + dy) / 2][(x + dx) / 2] = '.';
            y += dy / 2;
            x += dx / 2;
        } else {
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    generate_maze(maze);
    print_maze(maze);

    solve_maze(maze);

    return 0;
}