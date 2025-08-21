//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // Number of sites in the lattice
#define T 0.5 // Percolation threshold
#define TRIALS 10000 // Number of Monte Carlo trials

int top = -1; // Top of the stack
int stack[N*N]; // Stack for backtracking
int visited[N*N]; // Visited sites

// Function to initialize the lattice
void init() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            visited[i*N+j] = 0;
            stack[++top] = i*N+j;
        }
    }
}

// Function to check if a site is open
int is_open(int x, int y) {
    if (x >= 0 && x < N && y >= 0 && y < N) {
        if (visited[x*N+y] == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to percolate
void percolate() {
    int x, y;
    for (y = 0; y < N; y++) {
        for (x = 0; x < N; x++) {
            if (is_open(x, y)) {
                visited[x*N+y] = 1;
                stack[++top] = x*N+y;
            }
        }
    }
}

// Function to check for percolation
int check_percolation() {
    int i;
    for (i = 0; i <= top; i++) {
        int x = stack[i] / N;
        int y = stack[i] % N;
        if (x == 0 && y == 0) {
            return 1;
        }
        if (x == N-1 && y == N-1) {
            return 1;
        }
    }
    return 0;
}

// Function to run Monte Carlo simulation
int run_simulation() {
    int i;
    for (i = 0; i < TRIALS; i++) {
        init();
        percolate();
        if (check_percolation()) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    int result = run_simulation();
    if (result == 1) {
        printf("Percolation occurs.\n");
    } else {
        printf("Percolation does not occur.\n");
    }
    return 0;
}