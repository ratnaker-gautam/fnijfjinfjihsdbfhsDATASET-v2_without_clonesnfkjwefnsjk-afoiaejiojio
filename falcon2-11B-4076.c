//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int grid[20][20];
    int i, j, r, c, p, q;
    int occupied[20][20];
    int seed[3];
    int random_seed = time(NULL);
    srand(random_seed);

    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            grid[i][j] = 0;
            occupied[i][j] = 0;
        }
    }

    // Initialize the seed
    seed[0] = 1;
    seed[1] = 2;
    seed[2] = 3;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            grid[seed[i]][seed[j]] = 1;
            occupied[seed[i]][seed[j]] = 1;
        }
    }

    printf("Initial seed:\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%d ", grid[seed[i]][seed[j]]);
        }
        printf("\n");
    }

    int steps = 0;
    int num_occupied = 0;
    int max_occupied = 0;
    int num_steps_to_max_occupied = 0;

    // Percolation simulation
    while (num_occupied < 100) {
        num_occupied = 0;
        num_steps_to_max_occupied = 0;

        for (i = 0; i < 20; i++) {
            for (j = 0; j < 20; j++) {
                if (grid[i][j] == 1 && occupied[i][j] == 0) {
                    r = i;
                    c = j;
                    while (r >= 0 && r < 20 && c >= 0 && c < 20 && grid[r][c] == 1) {
                        p = r;
                        q = c;
                        grid[p][q] = 0;
                        occupied[p][q] = 0;
                        num_occupied++;
                        if (num_occupied == max_occupied) {
                            num_steps_to_max_occupied++;
                        }
                        r--;
                        c--;
                    }
                }
            }
        }

        printf("\nStep %d: %d occupied cells out of %d steps to reach maximum number of occupied cells.\n", steps, num_occupied, num_steps_to_max_occupied);

        if (num_occupied == 100) {
            break;
        }

        steps++;
    }

    printf("Final state:\n");
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}