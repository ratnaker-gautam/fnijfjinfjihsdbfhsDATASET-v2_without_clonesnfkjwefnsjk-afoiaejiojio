//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: scientific
// Percolation Simulator in C

// Header Files
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define Grid Size and Threshold
#define GRID_SIZE 100
#define THRESHOLD 0.5927

// Define Grid and Cluster Data Structures
typedef struct grid_cell {
    int is_open;
    int cluster_id;
} grid_cell;

typedef struct cluster {
    int size;
    int *cells;
} cluster;

// Global Variables
grid_cell grid[GRID_SIZE][GRID_SIZE];
cluster clusters[GRID_SIZE * GRID_SIZE];
int num_clusters = 0;

// Function Declarations
void initialize_grid();
void open_cell(int row, int col);
int find_cluster(int row, int col);
void merge_clusters(int cluster1, int cluster2);
int check_percolation();
void print_grid();
void free_memory();

int main() {
    // Seed Random Number Generator
    srand(time(NULL));

    // Initialize Grid
    initialize_grid();

    // Open Cells Randomly
    int num_open_cells = 0;
    while (num_open_cells < GRID_SIZE * GRID_SIZE * THRESHOLD) {
        int row = rand() % GRID_SIZE;
        int col = rand() % GRID_SIZE;
        if (!grid[row][col].is_open) {
            open_cell(row, col);
            num_open_cells++;
        }
    }

    // Print Grid
    print_grid();

    // Check Percolation
    if (check_percolation()) printf("Percolation occurs!\n");
    else printf("Percolation does not occur!\n");

    // Free Memory
    free_memory();

    return 0;
}

// Function Implementations

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].is_open = 0;
            grid[i][j].cluster_id = -1;
        }
    }
}

void open_cell(int row, int col) {
    grid[row][col].is_open = 1;

    // Find Cluster ID for the Cell
    int cluster_id = find_cluster(row, col);

    // Assign Cluster ID to the Cell
    grid[row][col].cluster_id = cluster_id;

    // Merge Clusters If Necessary
    if (cluster_id == -1) { // Create New Cluster
        clusters[num_clusters].size = 1;
        clusters[num_clusters].cells = malloc(sizeof(int));
        clusters[num_clusters].cells[0] = row * GRID_SIZE + col;
        num_clusters++;
    } else { // Merge With Existing Cluster
        int cluster1 = clusters[cluster_id].size;
        int *cells1 = clusters[cluster_id].cells;
        for (int i = 0; i < cluster1; i++) {
            int cell = cells1[i];
            int cell_row = cell / GRID_SIZE;
            int cell_col = cell % GRID_SIZE;
            if (grid[cell_row][cell_col].cluster_id != cluster_id) {
                merge_clusters(cluster_id, grid[cell_row][cell_col].cluster_id);
            }
        }
    }
}

int find_cluster(int row, int col) {
    // Check Adjacent Cells
    if (row > 0 && grid[row - 1][col].is_open) return grid[row - 1][col].cluster_id;
    if (col > 0 && grid[row][col - 1].is_open) return grid[row][col - 1].cluster_id;
    if (row < GRID_SIZE - 1 && grid[row + 1][col].is_open) return grid[row + 1][col].cluster_id;
    if (col < GRID_SIZE - 1 && grid[row][col + 1].is_open) return grid[row][col + 1].cluster_id;

    // No Adjacent Cells Open
    return -1;
}

void merge_clusters(int cluster1, int cluster2) {
    // Find Clusters to Merge
    cluster *c1 = &clusters[cluster1];
    cluster *c2 = &clusters[cluster2];

    // Merge Clusters
    int new_size = c1->size + c2->size;
    int *new_cells = malloc(sizeof(int) * new_size);
    for (int i = 0; i < c1->size; i++) new_cells[i] = c1->cells[i];
    for (int i = 0; i < c2->size; i++) new_cells[c1->size + i] = c2->cells[i];

    // Update Cluster Information
    c1->size = new_size;
    c1->cells = new_cells;

    // Assign New Cluster ID to Cells in Cluster 2
    for (int i = 0; i < c2->size; i++) {
        int cell = c2->cells[i];
        int cell_row = cell / GRID_SIZE;
        int cell_col = cell % GRID_SIZE;
        grid[cell_row][cell_col].cluster_id = cluster1;
    }
}

int check_percolation() {
    // Check if Any Cluster Spans Top and Bottom
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[0][i].is_open) {
            int cluster_id = grid[0][i].cluster_id;

            for (int j = 0; j < num_clusters; j++) {
                if (j == cluster_id) continue;

                if (clusters[j].size > GRID_SIZE) {
                    return 1;
                }
            }
        }
    }

    // No Cluster Spans Top and Bottom
    return 0;
}

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j].is_open);
        }
        printf("\n");
    }
    printf("\n");
}

void free_memory() {
    for (int i = 0; i < num_clusters; i++) {
        free(clusters[i].cells);
    }
}