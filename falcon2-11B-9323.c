//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define PERCENT 50

typedef struct {
    int x;
    int y;
} Point;

int main(int argc, char **argv) {
    srand(time(NULL));

    int grid[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    Point start = {rand() % SIZE, rand() % SIZE};
    Point end = {rand() % SIZE, rand() % SIZE};
    Point current = start;
    int steps = 0;

    while (current.x!= end.x || current.y!= end.y) {
        int neighbors = 0;
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }
                int new_x = current.x + i;
                int new_y = current.y + j;
                if (new_x >= 0 && new_x < SIZE && new_y >= 0 && new_y < SIZE) {
                    neighbors++;
                }
            }
        }

        if (rand() % 100 < PERCENT) {
            int num_neighbors = rand() % 10 + 1;
            if (num_neighbors <= neighbors) {
                grid[current.x][current.y] = 1;
                current.x = rand() % SIZE;
                current.y = rand() % SIZE;
                steps++;
            }
        }
    }

    printf("Steps: %d\n", steps);

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j]) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}