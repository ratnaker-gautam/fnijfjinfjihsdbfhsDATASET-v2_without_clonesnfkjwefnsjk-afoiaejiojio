//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // number of sites
#define M 1000 // number of iterations

int site[N]; // site status (0 = empty, 1 = occupied)
int topp; // top of percolation
int bottomp; // bottom of percolation

void init() {
    int i;
    for (i = 0; i < N; i++) {
        site[i] = 0;
    }
    topp = 0;
    bottomp = N - 1;
}

void create() {
    int i;
    for (i = 0; i < N; i++) {
        site[i] = rand() % 2; // initialize site status randomly
    }
}

void display() {
    int i;
    for (i = 0; i < N; i++) {
        if (site[i] == 1) {
            printf("*");
        } else {
            printf(".");
        }
    }
    printf("\n");
}

int check() {
    int i;
    for (i = 0; i < N; i++) {
        if (site[i] == 1 && i < topp) {
            return 1;
        }
        if (site[i] == 1 && i > bottomp) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL)); // initialize random seed
    init();
    create();
    int i;
    for (i = 0; i < M; i++) {
        int x = rand() % N; // choose a site randomly
        int y = rand() % N;
        if (site[x] == 0 && site[y] == 0) {
            site[x] = 1;
            site[y] = 1;
        } else if (site[x] == 1 && site[y] == 0) {
            site[y] = 1;
        } else if (site[x] == 0 && site[y] == 1) {
            site[x] = 1;
        }
    }
    display();
    return 0;
}