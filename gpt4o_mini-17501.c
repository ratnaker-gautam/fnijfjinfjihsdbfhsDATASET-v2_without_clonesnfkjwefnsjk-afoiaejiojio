//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_DATA_POINTS 100
#define NUM_CLUSTERS 5
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.001

typedef struct {
    float coordinates[DIMENSIONS];
} DataPoint;

typedef struct {
    DataPoint centroid;
    DataPoint *points;
    int points_count;
} Cluster;

float distance(DataPoint *a, DataPoint *b) {
    float sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(a->coordinates[i] - b->coordinates[i], 2);
    }
    return sqrt(sum);
}

void initialize_data_points(DataPoint *data_points) {
    srand(time(NULL));
    for (int i = 0; i < NUM_DATA_POINTS; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            data_points[i].coordinates[j] = (float)(rand() % 100);
        }
    }
}

void initialize_clusters(Cluster *clusters, DataPoint *data_points) {
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        clusters[i].centroid = data_points[i]; // From initial data points
        clusters[i].points = malloc(NUM_DATA_POINTS * sizeof(DataPoint));
        clusters[i].points_count = 0;
    }
}

void assign_to_clusters(DataPoint *data_points, Cluster *clusters) {
    for (int i = 0; i < NUM_DATA_POINTS; i++) {
        float closest_distance = INFINITY;
        int cluster_index = 0;

        for (int j = 0; j < NUM_CLUSTERS; j++) {
            float dist = distance(&data_points[i], &clusters[j].centroid);
            if (dist < closest_distance) {
                closest_distance = dist;
                cluster_index = j;
            }
        }
        clusters[cluster_index].points[clusters[cluster_index].points_count++] = data_points[i];
    }
}

void update_centroids(Cluster *clusters) {
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        float sum[DIMENSIONS] = {0.0};
        for (int j = 0; j < clusters[i].points_count; j++) {
            for (int d = 0; d < DIMENSIONS; d++) {
                sum[d] += clusters[i].points[j].coordinates[d];
            }
        }
        for (int d = 0; d < DIMENSIONS; d++) {
            if (clusters[i].points_count != 0) {
                clusters[i].centroid.coordinates[d] = sum[d] / clusters[i].points_count;
            }
        }
    }
}

void clear_clusters(Cluster *clusters) {
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        clusters[i].points_count = 0;
    }
}

int main() {
    DataPoint data_points[NUM_DATA_POINTS];
    initialize_data_points(data_points);

    Cluster clusters[NUM_CLUSTERS];
    initialize_clusters(clusters, data_points);

    int iteration = 0;
    while (iteration < MAX_ITERATIONS) {
        assign_to_clusters(data_points, clusters);
        
        // Store old centroids for convergence check
        DataPoint old_centroids[NUM_CLUSTERS];
        for (int i = 0; i < NUM_CLUSTERS; i++) {
            old_centroids[i] = clusters[i].centroid;
        }

        update_centroids(clusters);
        clear_clusters(clusters);
        
        for (int i = 0; i < NUM_CLUSTERS; i++) {
            if (distance(&old_centroids[i], &clusters[i].centroid) < THRESHOLD) {
                printf("Convergenced at iteration %d for cluster %d\n", iteration, i);
            }
        }
        iteration++;
    }

    printf("Final Centroids:\n");
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        printf("Cluster %d: ( ", i);
        for (int d = 0; d < DIMENSIONS; d++) {
            printf("%f ", clusters[i].centroid.coordinates[d]);
        }
        printf(")\n");
    }

    // Free allocated memory
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        free(clusters[i].points);
    }

    return 0;
}