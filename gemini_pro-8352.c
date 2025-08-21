//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of survivors and the number of clusters
#define NUM_SURVIVORS 100
#define NUM_CLUSTERS 3

// Define the data structure for a survivor
typedef struct {
    int id;
    int x;
    int y;
} survivor;

// Define the data structure for a cluster
typedef struct {
    int id;
    int x;
    int y;
    int num_survivors;
} cluster;

// Create an array of survivors
survivor survivors[NUM_SURVIVORS];

// Create an array of clusters
cluster clusters[NUM_CLUSTERS];

// Initialize the survivors
void initialize_survivors() {
    for (int i = 0; i < NUM_SURVIVORS; i++) {
        survivors[i].id = i;
        survivors[i].x = rand() % 100;
        survivors[i].y = rand() % 100;
    }
}

// Initialize the clusters
void initialize_clusters() {
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        clusters[i].id = i;
        clusters[i].x = rand() % 100;
        clusters[i].y = rand() % 100;
        clusters[i].num_survivors = 0;
    }
}

// Assign survivors to clusters
void assign_survivors_to_clusters() {
    for (int i = 0; i < NUM_SURVIVORS; i++) {
        int closest_cluster = -1;
        double closest_distance = 1000000000;
        for (int j = 0; j < NUM_CLUSTERS; j++) {
            double distance = sqrt(pow(survivors[i].x - clusters[j].x, 2) + pow(survivors[i].y - clusters[j].y, 2));
            if (distance < closest_distance) {
                closest_cluster = j;
                closest_distance = distance;
            }
        }
        clusters[closest_cluster].num_survivors++;
    }
}

// Update the clusters
void update_clusters() {
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        int x = 0;
        int y = 0;
        for (int j = 0; j < NUM_SURVIVORS; j++) {
            if (survivors[j].id == clusters[i].id) {
                x += survivors[j].x;
                y += survivors[j].y;
            }
        }
        clusters[i].x = x / clusters[i].num_survivors;
        clusters[i].y = y / clusters[i].num_survivors;
    }
}

// Print the clusters
void print_clusters() {
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        printf("Cluster %d: (%d, %d), %d survivors\n", clusters[i].id, clusters[i].x, clusters[i].y, clusters[i].num_survivors);
    }
}

// Main function
int main() {
    // Initialize the survivors and clusters
    initialize_survivors();
    initialize_clusters();

    // Assign survivors to clusters
    assign_survivors_to_clusters();

    // Update the clusters
    update_clusters();

    // Print the clusters
    print_clusters();

    return 0;
}