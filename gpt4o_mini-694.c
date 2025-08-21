//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define THRESHOLD 0.01

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

double euclidean_distance(Point *a, Point *b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(a->coordinates[i] - b->coordinates[i], 2);
    }
    return sqrt(sum);
}

void init_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[rand() % num_points];
        clusters[i].point_count = 0;
    }
}

void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;
        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(&points[i], &clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].point_count == 0) continue;

        for (int d = 0; d < DIMENSIONS; d++) {
            double sum = 0.0;
            for (int p = 0; p < clusters[i].point_count; p++) {
                sum += clusters[i].points[p].coordinates[d];
            }
            clusters[i].centroid.coordinates[d] = sum / clusters[i].point_count;
        }
    }
}

int has_converged(Cluster old_clusters[], Cluster new_clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (euclidean_distance(&old_clusters[i].centroid, &new_clusters[i].centroid) > THRESHOLD) {
            return 0;
        }
    }
    return 1;
}

void print_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        printf("Centroid: ");
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%f ", clusters[i].centroid.coordinates[j]);
        }
        printf("\nPoints:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            for (int d = 0; d < DIMENSIONS; d++) {
                printf("%f ", clusters[i].points[j].coordinates[d]);
            }
            printf("\n");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int num_points = 20;
    int num_clusters = 3;
    Point points[MAX_POINTS];
    
    // Generating random points
    for (int i = 0; i < num_points; i++) {
        for (int d = 0; d < DIMENSIONS; d++) {
          points[i].coordinates[d] = (double)rand() / RAND_MAX * 100.0;
        }
    }

    Cluster clusters[MAX_CLUSTERS];
    init_clusters(clusters, num_clusters, points, num_points);

    Cluster old_clusters[MAX_CLUSTERS];
    do {
        for (int i = 0; i < num_clusters; i++) {
            old_clusters[i] = clusters[i];  // Save old clusters
            clusters[i].point_count = 0;     // Reset point count
        }

        assign_points_to_clusters(points, num_points, clusters, num_clusters);
        update_centroids(clusters, num_clusters);

    } while (!has_converged(old_clusters, clusters, num_clusters));

    print_clusters(clusters, num_clusters);

    return 0;
}