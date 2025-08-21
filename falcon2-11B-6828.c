//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define MAX_DISCS 100

int hanoi(int n, int from[], int to[]) {
    if (n == 1) {
        printf("Move disc 1 from peg %d to peg %d\n", from[0], to[0]);
        return 0;
    }

    int tmp;
    int steps[MAX_DISCS + 1][MAX_DISCS + 1];
    memset(steps, 0, sizeof(steps));

    for (int i = 1; i <= n; i++) {
        memset(steps[i], 0, sizeof(steps[i]));
    }

    steps[1][to[0]] = 1;

    for (int i = 1; i <= n; i++) {
        if (steps[i][from[i - 1]] == 0) {
            tmp = from[i - 1];
            from[i - 1] = to[i - 1];
            to[i - 1] = tmp;

            steps[i][tmp] = 1;
            steps[i][from[i - 1]] = 1;
            steps[i][to[i - 1]] = 1;

            if (i!= n) {
                tmp = from[i - 1];
                from[i - 1] = to[i];
                to[i] = tmp;

                steps[i + 1][tmp] = 1;
                steps[i + 1][from[i - 1]] = 1;
                steps[i + 1][to[i]] = 1;
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        printf("Move disc %d from peg %d to peg %d\n", i, from[i - 1], to[i - 1]);
    }

    return 0;
}

int main() {
    int n;
    int from[MAX_DISCS];
    int to[MAX_DISCS];

    printf("Enter the number of discs: ");
    scanf("%d", &n);

    printf("Enter the initial locations of the discs: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &from[i]);
    }

    printf("Enter the target locations of the discs: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &to[i]);
    }

    hanoi(n, from, to);

    return 0;
}