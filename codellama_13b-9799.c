//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define MAX_ITER 1000

int maze[HEIGHT][WIDTH];

void generate_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    for (int k = 0; k < MAX_ITER; k++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (maze[y][x] == 0) {
            maze[y][x] = 1;

            int count = 0;
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (maze[y + i][x + j] == 0) {
                        count++;
                    }
                }
            }

            if (count == 3) {
                maze[y][x] = 0;
            }
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generate_maze();
    print_maze();

    return 0;
}