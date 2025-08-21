//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // number of sites
#define T 1000 // number of Monte Carlo steps

// Function to initialize the system
void init(int *state) {
    for (int i = 0; i < N; i++) {
        state[i] = 0;
    }
}

// Function to update the system
void update(int *state) {
    int n = 0;
    for (int i = 0; i < N; i++) {
        if (state[i] == 0) {
            state[i] = 1;
            n++;
        }
    }

    if (n > 0) {
        printf("%d sites were updated.\n", n);
    }
}

// Function to check if the system is percolated
int check_percolation(int *state) {
    for (int i = 0; i < N; i++) {
        if (state[i] == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to run the Monte Carlo simulation
int main() {
    int state[N];
    init(state);

    int percolated = 0;
    for (int t = 0; t < T; t++) {
        update(state);
        if (check_percolation(state)) {
            percolated = 1;
            break;
        }
    }

    if (percolated) {
        printf("The system is percolated.\n");
    } else {
        printf("The system is not percolated.\n");
    }

    return 0;
}