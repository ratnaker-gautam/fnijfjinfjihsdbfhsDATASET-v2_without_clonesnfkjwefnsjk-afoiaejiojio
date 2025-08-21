//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 3

int main(int argc, char *argv[]) {
    srand(time(NULL));
    int n = (rand() % 10) + 1; // Random number of disks between 1 and 10
    printf("Number of disks: %d\n", n);

    int discs[N];
    for (int i = 0; i < N; i++) {
        discs[i] = i + 1;
    }

    printf("Initial configuration: ");
    for (int i = 0; i < N; i++) {
        printf("%d ", discs[i]);
    }
    printf("\n");

    int moves[N][N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                moves[i][j][k] = 0;
            }
        }
    }

    moves[0][0][1] = 1; // Move disk 1 from source to target
    moves[0][1][2] = 1; // Move disk 2 from source to auxiliary

    int source = 0;
    int target = 2;
    int auxiliary = 1;

    int current_disc = 1;
    while (current_disc <= n) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                for (int k = 0; k < N; k++) {
                    if (moves[i][j][k] == 1) {
                        printf("Move %d from %d to %d\n", current_disc, j, k);
                        current_disc++;
                    }
                }
            }
        }
        printf("\n");

        int move = moves[source][target][auxiliary];
        if (move == 1) {
            moves[source][target][auxiliary] = 0;
            moves[target][auxiliary][2] = 1;
        } else if (move == 2) {
            moves[source][target][auxiliary] = 0;
            moves[source][2][auxiliary] = 1;
        } else {
            moves[source][target][auxiliary] = 0;
            moves[target][auxiliary][source] = 1;
        }

        source = target;
        target = auxiliary;
        auxiliary = (source + target) % N;
    }

    printf("Final configuration: ");
    for (int i = 0; i < N; i++) {
        printf("%d ", discs[i]);
    }
    printf("\n");

    return 0;
}