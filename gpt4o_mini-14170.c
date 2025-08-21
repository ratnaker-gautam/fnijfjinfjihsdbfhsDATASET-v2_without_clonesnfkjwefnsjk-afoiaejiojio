//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_POINTS 100
#define DIMENSIONS 2
#define K_CLUSTERS 3

typedef struct {
    double coordinates[DIMENSIONS];
    int cluster_id;
} Point;

typedef struct {
    double centroid[DIMENSIONS];
    int count;
} Cluster;

double euclidean_distance(const double *a, const double *b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += (a[i] - b[i]) * (a[i] - b[i]);
    }
    return sqrt(sum);
}

void initialize_points(Point *points) {
    for (int i = 0; i < NUM_POINTS; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coordinates[j] = rand() % 100; // Random point in [0, 100)
        }
        points[i].cluster_id = -1; // Unassigned at the beginning
    }
}

void initialize_clusters(Cluster *clusters) {
    for (int i = 0; i < K_CLUSTERS; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid[j] = rand() % 100; // Random centroid in [0, 100)
        }
        clusters[i].count = 0; // Initialize count of points in each cluster
    }
}

void assign_clusters(Point *points, Cluster *clusters) {
    for (int i = 0; i < NUM_POINTS; i++) {
        double min_distance = INFINITY;
        int cluster_id = -1;

        for (int j = 0; j < K_CLUSTERS; j++) {
            double distance = euclidean_distance(points[i].coordinates, clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_id = j;
            }
        }
        points[i].cluster_id = cluster_id;
    }
}

void update_centroids(Point *points, Cluster *clusters) {
    // Reset clusters
    for (int i = 0; i < K_CLUSTERS; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid[j] = 0;
        }
        clusters[i].count = 0;
    }

    // Sum up points in each cluster
    for (int i = 0; i < NUM_POINTS; i++) {
        int cluster_id = points[i].cluster_id;
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[cluster_id].centroid[j] += points[i].coordinates[j];
        }
        clusters[cluster_id].count++;
    }

    // Average for new centroids
    for (int i = 0; i < K_CLUSTERS; i++) {
        if (clusters[i].count > 0) {
            for (int j = 0; j < DIMENSIONS; j++) {
                clusters[i].centroid[j] /= clusters[i].count;
            }
        }
    }
}

int main() {
    srand(time(0));

    Point points[NUM_POINTS];
    Cluster clusters[K_CLUSTERS];

    initialize_points(points);
    initialize_clusters(clusters);

    int iterations = 10; // Limit the number of iterations

    for (int it = 0; it < iterations; it++) {
        assign_clusters(points, clusters);
        update_centroids(points, clusters);
    }

    // Output results
    for (int i = 0; i < K_CLUSTERS; i++) {
        printf("Cluster %d centroid: (", i);
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%.2f", clusters[i].centroid[j]);
            if (j < DIMENSIONS - 1) {
                printf(", ");
            }
        }
        printf(")\n");
    }

    for (int i = 0; i < NUM_POINTS; i++) {
        printf("Point (%.2f, %.2f) assigned to cluster %d\n", points[i].coordinates[0], points[i].coordinates[1], points[i].cluster_id);
    }

    return 0;
}