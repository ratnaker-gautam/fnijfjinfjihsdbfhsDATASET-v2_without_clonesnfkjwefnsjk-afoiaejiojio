//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH 20
#define GRID_HEIGHT 20

// Probability of a site being open
#define P 0.5

// Data structures
typedef struct site {
    int x;
    int y;
    int open;
} site;

typedef struct cluster {
    int size;
    site* sites[GRID_WIDTH * GRID_HEIGHT];
} cluster;

// Function prototypes
void create_grid(site grid[GRID_WIDTH][GRID_HEIGHT]);
void print_grid(site grid[GRID_WIDTH][GRID_HEIGHT]);
void open_sites(site grid[GRID_WIDTH][GRID_HEIGHT]);
void find_clusters(site grid[GRID_WIDTH][GRID_HEIGHT], cluster* clusters);
void print_clusters(cluster* clusters);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the grid
    site grid[GRID_WIDTH][GRID_HEIGHT];
    create_grid(grid);

    // Print the grid
    print_grid(grid);

    // Open the sites
    open_sites(grid);

    // Find the clusters
    cluster clusters[GRID_WIDTH * GRID_HEIGHT];
    find_clusters(grid, clusters);

    // Print the clusters
    print_clusters(clusters);

    return 0;
}

// Function to create the grid
void create_grid(site grid[GRID_WIDTH][GRID_HEIGHT]) {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].open = 0;
        }
    }
}

// Function to print the grid
void print_grid(site grid[GRID_WIDTH][GRID_HEIGHT]) {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            printf("%d ", grid[i][j].open);
        }
        printf("\n");
    }
}

// Function to open the sites
void open_sites(site grid[GRID_WIDTH][GRID_HEIGHT]) {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            if ((double)rand() / RAND_MAX < P) {
                grid[i][j].open = 1;
            }
        }
    }
}

// Function to find the clusters
void find_clusters(site grid[GRID_WIDTH][GRID_HEIGHT], cluster* clusters) {
    int cluster_count = 0;

    // Loop through the grid
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            // If the site is open, add it to the current cluster
            if (grid[i][j].open == 1) {
                clusters[cluster_count].size++;
                clusters[cluster_count].sites[clusters[cluster_count].size - 1] = &grid[i][j];
            }
        }
    }

    // Increment the cluster count
    cluster_count++;
}

// Function to print the clusters
void print_clusters(cluster* clusters) {
    for (int i = 0; i < GRID_WIDTH * GRID_HEIGHT; i++) {
        if (clusters[i].size > 0) {
            printf("Cluster %d: ", i);
            for (int j = 0; j < clusters[i].size; j++) {
                printf("(%d, %d) ", clusters[i].sites[j]->x, clusters[i].sites[j]->y);
            }
            printf("\n");
        }
    }
}