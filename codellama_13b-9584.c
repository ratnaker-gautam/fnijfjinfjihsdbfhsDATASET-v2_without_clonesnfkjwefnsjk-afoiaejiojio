//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: immersive
// Percolation Simulator Example Program
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define N 100 // number of sites
#define M 100 // number of simulations
#define R 1000 // number of runs per simulation
#define P 0.5 // probability of percolation

typedef struct {
    int site;
    bool is_percolated;
} Percolation;

void print_site(Percolation* sites, int i) {
    if (sites[i].is_percolated) {
        printf("*");
    } else {
        printf(" ");
    }
}

void print_sites(Percolation* sites) {
    for (int i = 0; i < N; i++) {
        print_site(sites, i);
    }
    printf("\n");
}

void initialize_sites(Percolation* sites) {
    for (int i = 0; i < N; i++) {
        sites[i].site = i;
        sites[i].is_percolated = false;
    }
}

void connect_sites(Percolation* sites, int i, int j) {
    sites[i].is_percolated = true;
    sites[j].is_percolated = true;
}

void simulate_percolation(Percolation* sites) {
    int i, j;
    for (int r = 0; r < R; r++) {
        for (int k = 0; k < N; k++) {
            i = rand() % N;
            j = rand() % N;
            if (i != j && !sites[i].is_percolated && !sites[j].is_percolated) {
                connect_sites(sites, i, j);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Percolation sites[N];
    initialize_sites(sites);
    for (int m = 0; m < M; m++) {
        simulate_percolation(sites);
        print_sites(sites);
    }
    return 0;
}