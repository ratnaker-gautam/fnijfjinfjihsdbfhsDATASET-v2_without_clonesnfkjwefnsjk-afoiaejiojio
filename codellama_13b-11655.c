//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Cryptic
// Procedurally Generated Maze in Cryptic Style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // size of maze (N x N)
#define WALL '#'
#define PATH ' '

int maze[N][N]; // 2D array to store the maze

void generate_maze() {
    // initialize the maze with walls
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            maze[i][j] = WALL;
        }
    }

    // randomly set some cells to path
    for (int i = 0; i < N * N / 2; i++) {
        int row = rand() % N;
        int col = rand() % N;
        maze[row][col] = PATH;
    }

    // generate the maze using the "recursive backtracker" algorithm
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == PATH) {
                // mark the current cell as visited
                maze[i][j] = 1;

                // recursively visit the neighboring cells
                int row = i + (rand() % 3 - 1);
                int col = j + (rand() % 3 - 1);
                if (row >= 0 && row < N && col >= 0 && col < N && maze[row][col] == WALL) {
                    maze[row][col] = PATH;
                    generate_maze(row, col);
                }
            }
        }
    }
}

void print_maze() {
    // print the maze to the console
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c", maze[i][j] == PATH ? ' ' : '#');
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator
    generate_maze();
    print_maze();
    return 0;
}