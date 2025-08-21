//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Grid size
#define P 0.5 // Probability of a site being open

// Initialize the grid with random values
void init_grid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = (rand() < P * RAND_MAX);
        }
    }
}

// Print the grid
void print_grid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Check if a site is open
int is_open(int grid[N][N], int i, int j) {
    return grid[i][j] == 1;
}

// Check if a site is part of the largest cluster
int is_in_cluster(int grid[N][N], int i, int j, int cluster[N][N]) {
    return cluster[i][j] == 1;
}

// Find the size of the largest cluster
int find_largest_cluster(int grid[N][N]) {
    // Initialize the cluster matrix
    int cluster[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cluster[i][j] = 0;
        }
    }

    // Find the largest cluster
    int max_cluster_size = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (is_open(grid, i, j) && !is_in_cluster(grid, i, j, cluster)) {
                // Start a new cluster
                int cluster_size = 1;
                cluster[i][j] = 1;

                // Perform BFS to find all sites in the cluster
                int queue[N * N];
                int front = 0;
                int rear = 0;
                queue[rear++] = i * N + j;
                while (front != rear) {
                    int current_site = queue[front++];
                    int current_i = current_site / N;
                    int current_j = current_site % N;
                    for (int k = -1; k <= 1; k++) {
                        for (int l = -1; l <= 1; l++) {
                            int neighbor_i = current_i + k;
                            int neighbor_j = current_j + l;
                            if (neighbor_i >= 0 && neighbor_i < N && neighbor_j >= 0 && neighbor_j < N &&
                                is_open(grid, neighbor_i, neighbor_j) && !is_in_cluster(grid, neighbor_i, neighbor_j, cluster)) {
                                cluster[neighbor_i][neighbor_j] = 1;
                                queue[rear++] = neighbor_i * N + neighbor_j;
                                cluster_size++;
                            }
                        }
                    }
                }

                // Update the maximum cluster size
                if (cluster_size > max_cluster_size) {
                    max_cluster_size = cluster_size;
                }
            }
        }
    }

    return max_cluster_size;
}

// Perform the percolation experiment
double do_experiment(int grid[N][N]) {
    // Initialize the grid
    init_grid(grid);

    // Find the size of the largest cluster
    int max_cluster_size = find_largest_cluster(grid);

    // Calculate the probability of percolation
    double probability_of_percolation = (double)max_cluster_size / (N * N);

    return probability_of_percolation;
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Initialize the grid
    int grid[N][N];

    // Perform the percolation experiment
    double probability_of_percolation = do_experiment(grid);

    // Print the probability of percolation
    printf("Probability of percolation: %f\n", probability_of_percolation);

    return 0;
}