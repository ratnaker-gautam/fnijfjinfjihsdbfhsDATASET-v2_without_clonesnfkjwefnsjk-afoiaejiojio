//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_CLUSTERS 5
#define MAX_POINTS 100
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.001

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

double euclidean_distance(Point a, Point b) {
    double distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(distance);
}

void initialize_clusters(Cluster* clusters, int k) {
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid.coordinates[j] = rand() % 100; // random initialization
        }
        clusters[i].num_points = 0;
    }
}

void assign_points_to_clusters(Point* points, int num_points, Cluster* clusters, int k) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;
        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        clusters[cluster_index].points[clusters[cluster_index].num_points++] = points[i];
    }
}

void calculate_new_centroids(Cluster* clusters, int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].num_points == 0) continue; // Avoid division by zero
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid.coordinates[j] = 0;
        }
        for (int j = 0; j < clusters[i].num_points; j++) {
            for (int d = 0; d < DIMENSIONS; d++) {
                clusters[i].centroid.coordinates[d] += clusters[i].points[j].coordinates[d];
            }
        }
        for (int d = 0; d < DIMENSIONS; d++) {
            clusters[i].centroid.coordinates[d] /= clusters[i].num_points;
        }
    }
}

int has_converged(Cluster* old_clusters, Cluster* new_clusters, int k) {
    for (int i = 0; i < k; i++) {
        if (euclidean_distance(old_clusters[i].centroid, new_clusters[i].centroid) > THRESHOLD) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void k_means(Point* points, int num_points, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k);

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        for (int i = 0; i < k; i++) {
            clusters[i].num_points = 0; // Reset point count
        }

        assign_points_to_clusters(points, num_points, clusters, k);

        Cluster old_clusters[MAX_CLUSTERS];
        for (int i = 0; i < k; i++) {
            old_clusters[i] = clusters[i]; // Keep old state
        }

        calculate_new_centroids(clusters, k);

        if (has_converged(old_clusters, clusters, k)) {
            printf("Converged after %d iterations.\n", iter + 1);
            break;
        }
    }

    // Print final clusters
    for (int i = 0; i < k; i++) {
        printf("Cluster %d Centroid: (%f, %f)\n", i, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("\t(%f, %f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
    }
}

int main() {
    srand(time(NULL));
    int num_points = 20, k = 3;
    Point points[MAX_POINTS];

    // Generate random points
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = rand() % 100;
        points[i].coordinates[1] = rand() % 100;
    }

    k_means(points, num_points, k);

    return 0;
}