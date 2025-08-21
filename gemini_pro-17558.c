//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DATA_SIZE 10000
#define CLUSTER_COUNT 5

typedef struct {
    double x;
    double y;
} Point;

Point data[DATA_SIZE];
int cluster_assignments[DATA_SIZE];
Point cluster_centroids[CLUSTER_COUNT];

// Initialize the data points with random values.
void initialize_data() {
    for (int i = 0; i < DATA_SIZE; i++) {
        data[i].x = (double)rand() / RAND_MAX;
        data[i].y = (double)rand() / RAND_MAX;
    }
}

// Initialize the cluster centroids with random values.
void initialize_centroids() {
    for (int i = 0; i < CLUSTER_COUNT; i++) {
        cluster_centroids[i].x = (double)rand() / RAND_MAX;
        cluster_centroids[i].y = (double)rand() / RAND_MAX;
    }
}

// Assign each data point to its closest cluster centroid.
void assign_clusters() {
    for (int i = 0; i < DATA_SIZE; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;

        for (int j = 0; j < CLUSTER_COUNT; j++) {
            double distance = sqrt(pow(data[i].x - cluster_centroids[j].x, 2) + pow(data[i].y - cluster_centroids[j].y, 2));

            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }

        cluster_assignments[i] = closest_cluster;
    }
}

// Update the cluster centroids to be the average of the points assigned to them.
void update_centroids() {
    for (int i = 0; i < CLUSTER_COUNT; i++) {
        int cluster_size = 0;
        cluster_centroids[i].x = 0;
        cluster_centroids[i].y = 0;

        for (int j = 0; j < DATA_SIZE; j++) {
            if (cluster_assignments[j] == i) {
                cluster_size++;
                cluster_centroids[i].x += data[j].x;
                cluster_centroids[i].y += data[j].y;
            }
        }

        cluster_centroids[i].x /= cluster_size;
        cluster_centroids[i].y /= cluster_size;
    }
}

// Repeat the assignment and update steps until the cluster assignments no longer change.
void cluster() {
    int previous_cluster_assignments[DATA_SIZE];

    do {
        memcpy(previous_cluster_assignments, cluster_assignments, sizeof(int) * DATA_SIZE);

        assign_clusters();
        update_centroids();
    } while (memcmp(previous_cluster_assignments, cluster_assignments, sizeof(int) * DATA_SIZE) != 0);
}

// Print the cluster assignments and the cluster centroids.
void print_results() {
    printf("Cluster assignments:\n");
    for (int i = 0; i < DATA_SIZE; i++) {
        printf("%d ", cluster_assignments[i]);
    }
    printf("\n");

    printf("Cluster centroids:\n");
    for (int i = 0; i < CLUSTER_COUNT; i++) {
        printf("(%.2f, %.2f)\n", cluster_centroids[i].x, cluster_centroids[i].y);
    }
}

int main() {
    initialize_data();
    initialize_centroids();
    cluster();
    print_results();

    return 0;
}