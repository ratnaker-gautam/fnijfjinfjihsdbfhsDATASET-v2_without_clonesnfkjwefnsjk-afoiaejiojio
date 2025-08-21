//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000  // Number of sites
#define B 0.5   // Probability of bonding
#define T 2     // Number of trials

int sites[N];  // Array of sites
int n;          // Number of occupied sites
int p;          // Probability of percolation

void init() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        sites[i] = 0;
    }
    n = 0;
    p = (1 - B) * pow(B, T - 1);
}

void percolate() {
    int x = rand() % N;
    int y = rand() % N;
    if (sites[x] == 1 && sites[y] == 1) {
        sites[x] = 2;
        sites[y] = 2;
        n += 2;
    } else if (sites[x] == 0 && sites[y] == 1) {
        sites[x] = 1;
        n++;
    }
}

void print() {
    int count = 0;
    for (int i = 0; i < N; i++) {
        if (sites[i] == 1) {
            count++;
        }
    }
    printf("Occupied sites: %d\n", count);
    printf("Percolation probability: %.2f\n", p);
}

int main() {
    init();
    for (int i = 0; i < T; i++) {
        percolate();
    }
    print();
    return 0;
}