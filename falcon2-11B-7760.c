//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int grid[100][100];
    int i, j, num_neighbors;
    int visited[100][100];

    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            visited[i][j] = 0;
        }
    }

    srand(time(NULL));
    int num_steps = 1000;
    int step = 0;

    while (step < num_steps) {
        int random_x = rand() % 100;
        int random_y = rand() % 100;

        if (visited[random_x][random_y] == 0) {
            visited[random_x][random_y] = 1;

            num_neighbors = 0;

            for (i = random_x - 1; i <= random_x + 1; i++) {
                if (i >= 0 && i < 100) {
                    for (j = random_y - 1; j <= random_y + 1; j++) {
                        if (j >= 0 && j < 100) {
                            if (grid[i][j] == 1) {
                                num_neighbors++;
                            }
                        }
                    }
                }
            }

            if (num_neighbors > 4) {
                grid[random_x][random_y] = 1;
            }
        }

        step++;
    }

    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}