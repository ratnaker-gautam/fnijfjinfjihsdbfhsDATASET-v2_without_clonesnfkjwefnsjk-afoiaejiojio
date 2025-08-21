//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 10
#define MAX_POINTS 100
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

double euclidean_distance(Point a, Point b) {
    double sum = 0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(sum);
}

void update_centroid(Cluster *cluster) {
    for (int i = 0; i < DIMENSIONS; i++) {
        cluster->centroid.coordinates[i] = 0;
    }

    for (int i = 0; i < cluster->num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            cluster->centroid.coordinates[j] += cluster->points[i].coordinates[j];
        }
    }

    for (int i = 0; i < DIMENSIONS; i++) {
        cluster->centroid.coordinates[i] /= cluster->num_points;
    }
}

int assign_cluster(Point point, Cluster clusters[], int num_clusters) {
    int cluster_index = 0;
    double min_distance = euclidean_distance(point, clusters[0].centroid);

    for (int i = 1; i < num_clusters; i++) {
        double distance = euclidean_distance(point, clusters[i].centroid);
        if (distance < min_distance) {
            min_distance = distance;
            cluster_index = i;
        }
    }
    return cluster_index;
}

void k_means(Point points[], int num_points, int k) {
    Cluster clusters[MAX_CLUSTERS];

    // Initialize clusters with random points as centroids
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[i];
        clusters[i].num_points = 0;
    }

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        // Clear previous cluster points
        for (int i = 0; i < k; i++) {
            clusters[i].num_points = 0;
        }

        // Assign points to the nearest centroid
        for (int i = 0; i < num_points; i++) {
            int cluster_index = assign_cluster(points[i], clusters, k);
            clusters[cluster_index].points[clusters[cluster_index].num_points++] = points[i];
        }

        // Update centroids of clusters
        for (int i = 0; i < k; i++) {
            update_centroid(&clusters[i]);
        }
    }

    // Print final clusters
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid = (", i + 1);
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%f", clusters[i].centroid.coordinates[j]);
            if (j < DIMENSIONS - 1) {
                printf(", ");
            }
        }
        printf(")\n");
        printf("Points in this cluster:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("  (");
            for (int d = 0; d < DIMENSIONS; d++) {
                printf("%f", clusters[i].points[j].coordinates[d]);
                if (d < DIMENSIONS - 1) {
                    printf(", ");
                }
            }
            printf(")\n");
        }
    }
}

int main() {
    Point points[MAX_POINTS] = {
        {{1.0, 2.0}}, {{1.5, 1.8}}, {{5.0, 8.0}}, 
        {{8.0, 8.0}}, {{1.0, 0.6}}, {{9.0, 11.0}}, 
        {{8.0, 2.0}}, {{10.0, 2.0}}, {{9.0, 3.0}}
    };
    
    int num_points = 9;
    int k = 3; // Number of clusters
    k_means(points, num_points, k);

    return 0;
}