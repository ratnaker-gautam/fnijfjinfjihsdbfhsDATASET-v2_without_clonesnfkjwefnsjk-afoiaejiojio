//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000

int main() {
    int board[HEIGHT][WIDTH];
    int top = 0;
    int bottom = HEIGHT - 1;
    int left = 0;
    int right = WIDTH - 1;
    int count = 0;
    int totalDrops = 0;

    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (board[y][x] == 0) {
            board[y][x] = 1;
            count++;
        }

        totalDrops++;

        if (totalDrops % 100 == 0) {
            system("clear");
            for (int j = 0; j < HEIGHT; j++) {
                for (int k = 0; k < WIDTH; k++) {
                    if (board[j][k] == 1) {
                        printf("\033[1;31mX\033[0m");
                    } else {
                        printf("\033[1;32m-\033[0m");
                    }
                }
                printf("\n");
            }
            printf("\nTotal Drops: %d\n", totalDrops);
            printf("Current Count: %d\n", count);
            fflush(stdout);
        }
    }

    return 0;
}