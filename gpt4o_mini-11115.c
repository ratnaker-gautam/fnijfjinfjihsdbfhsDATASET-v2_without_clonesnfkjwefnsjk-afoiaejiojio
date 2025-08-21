//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2 // 2D points

typedef struct {
    double coordinates[DIMENSIONS];
} DataPoint;

typedef struct {
    DataPoint centroid;
    DataPoint points[MAX_DATA_POINTS];
    int num_points;
} Cluster;

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; ++i) {
        clusters[i].centroid.coordinates[0] = (rand() % 100) / 10.0; // Random x-coordinate
        clusters[i].centroid.coordinates[1] = (rand() % 100) / 10.0; // Random y-coordinate
        clusters[i].num_points = 0;
    }
}

double calculate_distance(DataPoint *a, DataPoint *b) {
    return sqrt(pow(a->coordinates[0] - b->coordinates[0], 2) +
                pow(a->coordinates[1] - b->coordinates[1], 2));
}

int assign_to_clusters(DataPoint data[], int data_size, Cluster clusters[], int k) {
    int changes = 0;
    for (int i = 0; i < data_size; ++i) {
        double min_distance = INFINITY;
        int cluster_index = 0;

        for (int j = 0; j < k; ++j) {
            double distance = calculate_distance(&data[i], &clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        if (clusters[cluster_index].num_points < MAX_DATA_POINTS) {
            clusters[cluster_index].points[clusters[cluster_index].num_points++] = data[i];
            changes++;
        }
    }
    return changes;
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; ++i) {
        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].num_points; ++j) {
            sum_x += clusters[i].points[j].coordinates[0];
            sum_y += clusters[i].points[j].coordinates[1];
        }
        if (clusters[i].num_points > 0) {
            clusters[i].centroid.coordinates[0] = sum_x / clusters[i].num_points;
            clusters[i].centroid.coordinates[1] = sum_y / clusters[i].num_points;
        }
    }
}

void print_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; ++i) {
        printf("Cluster %d: Centroid(%.2f, %.2f)\n", i + 1,
               clusters[i].centroid.coordinates[0],
               clusters[i].centroid.coordinates[1]);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].num_points; ++j) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].coordinates[0],
                   clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }
}

int main() {
    int k = 3; // Number of desired clusters
    DataPoint data[MAX_DATA_POINTS]; // Data points array
    Cluster clusters[MAX_CLUSTERS];

    // Generate example data
    for (int i = 0; i < 20; ++i) {
        data[i].coordinates[0] = (rand() % 100) / 10.0; // Random x-coordinates
        data[i].coordinates[1] = (rand() % 100) / 10.0; // Random y-coordinates
    }

    initialize_clusters(clusters, k);
    int iterations = 0, changes;

    do {
        for (int i = 0; i < k; ++i) {
            clusters[i].num_points = 0; // Reset counts
        }

        changes = assign_to_clusters(data, 20, clusters, k); // Assign points to clusters
        update_centroids(clusters, k); // Update the centroids
        iterations++;
    } while (changes > 0 && iterations < 100);

    printf("K-Means Clustering Result after %d iterations:\n", iterations);
    print_clusters(clusters, k); // Print the result

    return 0;
}