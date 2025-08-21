//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Number of sites
#define M 1000 // Number of trials

// Structure for a site
typedef struct {
    int top; // 1 if there is a particle at the top
    int bottom; // 1 if there is a particle at the bottom
    int left; // 1 if there is a particle to the left
    int right; // 1 if there is a particle to the right
} Site;

// Function to initialize the sites
void init_sites(Site *sites) {
    for (int i = 0; i < N; i++) {
        sites[i].top = 0;
        sites[i].bottom = 0;
        sites[i].left = 0;
        sites[i].right = 0;
    }
}

// Function to check if a site is open
int is_open(Site *sites, int i, int j) {
    return!(sites[i].top || sites[i].bottom || sites[i].left || sites[i].right);
}

// Function to check if a site is full
int is_full(Site *sites, int i, int j) {
    return (sites[i].top && sites[i].bottom && sites[i].left && sites[i].right);
}

// Function to update the sites
void update_sites(Site *sites, int i, int j) {
    if (is_open(sites, i, j)) {
        sites[i].top = 1;
        sites[i].bottom = 1;
        sites[i].left = 1;
        sites[i].right = 1;
    } else if (is_full(sites, i, j)) {
        sites[i].top = 0;
        sites[i].bottom = 0;
        sites[i].left = 0;
        sites[i].right = 0;
    }
}

// Function to simulate percolation
void simulate_percolation(Site *sites) {
    srand(time(NULL));
    for (int i = 0; i < M; i++) {
        int x = rand() % N;
        int y = rand() % N;
        if (is_open(sites, x, y)) {
            update_sites(sites, x, y);
        }
    }
}

// Function to print the sites
void print_sites(Site *sites) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (sites[i].top) {
                printf("T");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Site sites[N][N];
    init_sites(sites);
    simulate_percolation(sites);
    print_sites(sites);
    return 0;
}