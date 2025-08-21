//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define START (0, 0)
#define END (WIDTH - 1, HEIGHT - 1)

int maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];
int path[HEIGHT][WIDTH];

// Function to generate a random maze
void generate_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

// Function to solve the maze using a depth-first search algorithm
void solve_maze(int x, int y) {
    int i, j;
    int directions[4] = { 0, 1, 0, -1 };
    int next_x, next_y;
    int count = 0;

    visited[y][x] = 1;
    path[y][x] = count++;

    while (1) {
        int r = rand() % 4;
        i = x + directions[r] * 2;
        j = y + directions[r] * 2;

        if (i >= 0 && i < WIDTH && j >= 0 && j < HEIGHT &&!visited[j][i] && maze[j][i] == 0) {
            visited[j][i] = 1;
            path[j][i] = count++;
            solve_maze(i, j);
        } else {
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    solve_maze(0, 0);

    printf("Maze:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j]) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }

    printf("\nSolution:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (path[i][j]!= 0) {
                printf(" %d ", path[i][j]);
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }

    return 0;
}