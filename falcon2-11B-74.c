//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: unmistakable
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main() {
    srand(time(NULL));

    int width = 100;
    int height = 100;
    int grid[height][width];

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            grid[i][j] = 1;
        }
    }

    for (int i = 0; i < 10000; i++) {
        int x = rand() % width;
        int y = rand() % height;
        int new_state = 1;
        int count = 0;

        if (x > 0 && grid[y][x-1] == 1) {
            new_state = 0;
            count++;
        }

        if (y > 0 && grid[y-1][x] == 1) {
            new_state = 0;
            count++;
        }

        if (x < width-1 && grid[y][x+1] == 1) {
            new_state = 0;
            count++;
        }

        if (y < height-1 && grid[y+1][x] == 1) {
            new_state = 0;
            count++;
        }

        if (new_state == 0) {
            grid[y][x] = 0;
        }
    }

    int count = 0;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }

    printf("Total clusters: %d\n", count);
    return 0;
}