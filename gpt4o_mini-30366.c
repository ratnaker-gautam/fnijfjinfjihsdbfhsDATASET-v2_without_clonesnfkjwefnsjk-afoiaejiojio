//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_CLUSTERS 10
#define MAX_DATA_POINTS 100
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.001

typedef struct {
    double coordinates[DIMENSIONS];
} DataPoint;

typedef struct {
    DataPoint centroid;
    int num_points;
    DataPoint points[MAX_DATA_POINTS];
} Cluster;

void initialize_data(DataPoint data[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        // Randomly generate 2D data points
        data[i].coordinates[0] = rand() % 100;
        data[i].coordinates[1] = rand() % 100;
    }
}

double calculate_distance(DataPoint *p1, DataPoint *p2) {
    return sqrt(pow(p1->coordinates[0] - p2->coordinates[0], 2) + 
                pow(p1->coordinates[1] - p2->coordinates[1], 2));
}

void initialize_clusters(Cluster clusters[], int num_clusters, DataPoint data[], int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = data[rand() % num_points]; // Randomly pick a data point as centroid
        clusters[i].num_points = 0;
    }
}

void assign_clusters(DataPoint data[], int num_points, Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_dist = INFINITY;
        int cluster_index = 0;

        // Assign the point to the nearest cluster
        for (int j = 0; j < num_clusters; j++) {
            double dist = calculate_distance(&data[i], &clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                cluster_index = j;
            }
        }

        // Add the point to the chosen cluster
        clusters[cluster_index].points[clusters[cluster_index].num_points++] = data[i];
    }
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double sum_x = 0;
        double sum_y = 0;

        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].coordinates[0];
            sum_y += clusters[i].points[j].coordinates[1];
        }

        // Update the centroid to be the mean of the assigned points
        if (clusters[i].num_points > 0) {
            clusters[i].centroid.coordinates[0] = sum_x / clusters[i].num_points;
            clusters[i].centroid.coordinates[1] = sum_y / clusters[i].num_points;
        }
    }
}

int has_converged(Cluster old_clusters[], Cluster new_clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (calculate_distance(&old_clusters[i].centroid, &new_clusters[i].centroid) > THRESHOLD) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void kmeans_clustering(DataPoint data[], int num_points, int num_clusters) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, num_clusters, data, num_points);

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        for (int i = 0; i < num_clusters; i++) {
            clusters[i].num_points = 0; // Reset point count
        }

        Cluster old_clusters[MAX_CLUSTERS];
        for (int i = 0; i < num_clusters; i++) {
            old_clusters[i] = clusters[i]; // Store old centroids
        }

        assign_clusters(data, num_points, clusters, num_clusters);
        update_centroids(clusters, num_clusters);

        if (has_converged(old_clusters, clusters, num_clusters)) {
            printf("Converged in %d iterations.\n", iter + 1);
            break;
        }
    }

    // Print final clusters and their centroids
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d - Centroid: (%.2f, %.2f) Points: ", i+1, 
               clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%.2f, %.2f) ", clusters[i].points[j].coordinates[0], 
                   clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    DataPoint data[MAX_DATA_POINTS];
    int num_points = 100; // Generate 100 data points
    int num_clusters = 3; // Number of clusters

    // Initialize the data points
    initialize_data(data, num_points);
    
    // Perform K-Means clustering
    kmeans_clustering(data, num_points, num_clusters);

    return 0;
}