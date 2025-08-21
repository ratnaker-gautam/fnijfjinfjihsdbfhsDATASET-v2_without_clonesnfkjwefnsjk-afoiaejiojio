//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_POINTS 100
#define NUM_CLUSTERS 5
#define DIMENSIONS 2
#define MAX_ITER 100

typedef struct {
    float coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int size;
    Point *points;
} Cluster;

float euclidean_distance(Point a, Point b) {
    float distance = 0.0f;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += (a.coordinates[i] - b.coordinates[i]) * (a.coordinates[i] - b.coordinates[i]);
    }
    return sqrt(distance);
}

void initialize_points(Point *points) {
    srand(time(NULL));
    for (int i = 0; i < NUM_POINTS; i++) {
        points[i].coordinates[0] = (float)(rand() % 100);
        points[i].coordinates[1] = (float)(rand() % 100);
    }
}

void initialize_clusters(Cluster *clusters, Point *points) {
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        clusters[i].centroid = points[i]; // Randomly initialize centroids
        clusters[i].size = 0;
        clusters[i].points = (Point *)malloc(NUM_POINTS * sizeof(Point));
    }
}

void assign_points_to_clusters(Point *points, Cluster *clusters) {
    for (int i = 0; i < NUM_POINTS; i++) {
        float min_distance = euclidean_distance(points[i], clusters[0].centroid);
        int best_cluster = 0;

        for (int j = 1; j < NUM_CLUSTERS; j++) {
            float distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                best_cluster = j;
            }
        }
        // Assign point to the best cluster
        clusters[best_cluster].points[clusters[best_cluster].size] = points[i];
        clusters[best_cluster].size++;
    }
}

void calculate_new_centroids(Cluster *clusters) {
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        Point new_centroid = {0};
        for (int j = 0; j < clusters[i].size; j++) {
            for (int d = 0; d < DIMENSIONS; d++) {
                new_centroid.coordinates[d] += clusters[i].points[j].coordinates[d];
            }
        }
        for (int d = 0; d < DIMENSIONS; d++) {
            new_centroid.coordinates[d] /= clusters[i].size;
        }
        clusters[i].centroid = new_centroid;
    }
}

int main() {
    Point points[NUM_POINTS];
    Cluster clusters[NUM_CLUSTERS];

    initialize_points(points);
    initialize_clusters(clusters, points);

    int iterations = 0;
    while (iterations < MAX_ITER) {
        // Reset the size of each cluster
        for (int i = 0; i < NUM_CLUSTERS; i++) {
            clusters[i].size = 0;
        }

        // Assign points to the closest cluster
        assign_points_to_clusters(points, clusters);

        // Calculate new centroids
        calculate_new_centroids(clusters);

        iterations++;
    }

    // Display the clustering result
    printf("Cyberpunk Clustering Results:\n");
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("  Centroid: (%.2f, %.2f)\n", clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        printf("  Points:\n");
        for (int j = 0; j < clusters[i].size; j++) {
            printf("    (%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }

    // Free allocated memory
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        free(clusters[i].points);
    }

    return 0;
}