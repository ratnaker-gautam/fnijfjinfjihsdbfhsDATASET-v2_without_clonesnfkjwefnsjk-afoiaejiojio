//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define START_X 0
#define START_Y 0
#define END_X WIDTH - 1
#define END_Y HEIGHT - 1

int maze[HEIGHT][WIDTH];
int solution[HEIGHT][WIDTH];

void generate_maze() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = rand() % 2;
        }
    }

    // Set start and end points
    maze[0][0] = 0;
    maze[HEIGHT - 1][WIDTH - 1] = 0;
}

void print_maze() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (maze[y][x] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void solve_maze() {
    int x, y;
    // Start at the bottom right corner and work backwards
    for (y = END_Y; y >= 0; y--) {
        for (x = END_X; x >= 0; x--) {
            // If we reach the start point, we've found a solution
            if (x == START_X && y == START_Y) {
                solution[y][x] = 1;
                return;
            }

            // Check if we can move up
            if (y - 1 >= 0 && maze[y - 1][x] == 0) {
                solution[y][x] = 1;
                solution[y - 1][x] = 1;
                y--;
            }

            // Check if we can move left
            if (x - 1 >= 0 && maze[y][x - 1] == 0) {
                solution[y][x] = 1;
                solution[y][x - 1] = 1;
                x--;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();
    solve_maze();
    printf("\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (solution[y][x] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}