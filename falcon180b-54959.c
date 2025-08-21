//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // number of sites
#define M 1000 // number of Monte Carlo steps
#define P 0.5 // probability of occupation

// Function to initialize the system
void init(int *s) {
    int i;
    for (i = 0; i < N; i++) {
        s[i] = 0; // initially all sites are vacant
    }
}

// Function to check if percolation occurs
int check_percolation(int *s) {
    int i, j;
    for (i = 0; i < N; i++) {
        if (s[i] == 1) { // if a site is occupied
            for (j = 0; j < N; j++) {
                if (i!= j && s[j] == 1) { // if there is another occupied site
                    return 1; // percolation occurs
                }
            }
        }
    }
    return 0; // no percolation
}

// Function to perform a Monte Carlo step
void monte_carlo_step(int *s) {
    int i, j;
    for (i = 0; i < N; i++) {
        if (s[i] == 0) { // if a site is vacant
            int count = 0;
            for (j = -1; j <= 1; j++) { // check neighboring sites
                if (i + j >= 0 && i + j < N && s[i + j] == 1) {
                    count++; // if a neighboring site is occupied, count it
                }
            }
            if (count == 1) { // if there is exactly one occupied neighboring site
                s[i] = 1; // occupy the site
            }
        }
    }
}

int main() {
    int s[N]; // initialize the system
    init(s);
    int t;
    for (t = 0; t < M; t++) { // perform Monte Carlo steps
        monte_carlo_step(s);
    }
    int percolation_occurred = check_percolation(s); // check if percolation occurs
    if (percolation_occurred) {
        printf("Percolation occurs.\n");
    } else {
        printf("No percolation.\n");
    }
    return 0;
}