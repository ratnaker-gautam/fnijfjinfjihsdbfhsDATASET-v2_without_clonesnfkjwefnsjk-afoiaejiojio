//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20
#define RADIUS 3

int main() {
    int board[HEIGHT][WIDTH];
    int i, j, k, l;
    int count = 0;
    int x, y, dx, dy, nx, ny, radius_sq;
    int max_iterations = 10000000;
    int iterations;
    int *stack;
    int stack_size = 0;
    int stack_capacity = 1000000;

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                x = i * WIDTH + j;
                dx = 0;
                dy = 1;
                iterations = 0;

                while (iterations < max_iterations) {
                    nx = x + dx;
                    ny = y + dy;

                    if (nx < 0 || ny < 0 || nx >= HEIGHT * WIDTH || ny >= HEIGHT * WIDTH) {
                        dx = -dx;
                        dy = -dy;
                    } else if (board[ny / WIDTH][nx / WIDTH] == 1) {
                        iterations++;
                    } else {
                        board[ny / WIDTH][nx / WIDTH] = 1;
                        count++;
                    }

                    x = nx;
                    y = ny;
                }
            }
        }
    }

    printf("Generated %d clouds.\n", count);

    return 0;
}