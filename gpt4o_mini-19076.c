//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.0001

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int size;
} Cluster;

void initialize_points(Point points[], int n) {
    for (int i = 0; i < n; i++) {
        points[i].coordinates[0] = rand() % 100; // X Coordinate
        points[i].coordinates[1] = rand() % 100; // Y Coordinate
    }
}

void create_cluster(Cluster* cluster, int dimensions) {
    for (int d = 0; d < dimensions; d++) {
        cluster->centroid.coordinates[d] = 0.0;
    }
    cluster->size = 0;
}

double euclidean_distance(Point* a, Point* b) {
    double sum = 0.0;
    for (int d = 0; d < DIMENSIONS; d++) {
        sum += pow(a->coordinates[d] - b->coordinates[d], 2);
    }
    return sqrt(sum);
}

void assign_points_to_clusters(Point points[], int n, Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].size = 0;
        create_cluster(&clusters[i], DIMENSIONS);
    }

    for (int i = 0; i < n; i++) {
        double min_distance = INFINITY;
        int assigned_cluster = 0;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(&points[i], &clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                assigned_cluster = j;
            }
        }

        clusters[assigned_cluster].centroid.coordinates[0] += points[i].coordinates[0];
        clusters[assigned_cluster].centroid.coordinates[1] += points[i].coordinates[1];
        clusters[assigned_cluster].size++;
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].size > 0) {
            clusters[i].centroid.coordinates[0] /= clusters[i].size;
            clusters[i].centroid.coordinates[1] /= clusters[i].size;
        }
    }
}

int converged(Cluster clusters[], Cluster previous_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (euclidean_distance(&clusters[i].centroid, &previous_clusters[i].centroid) > THRESHOLD) {
            return 0;
        }
    }
    return 1;
}

void print_clusters(Point points[], int n, Cluster clusters[], int k) {
    for (int i = 0; i < n; i++) {
        double min_distance = INFINITY;
        int assigned_cluster = 0;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(&points[i], &clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                assigned_cluster = j;
            }
        }

        if (assigned_cluster < 3) {
            printf("Point (%.2f, %.2f) assigned to Cluster %d\n", points[i].coordinates[0], points[i].coordinates[1]);
        }
    }
}

int main() {
    srand(time(0));
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    int n = 20;  // Number of points
    int k = 3;   // Number of clusters

    initialize_points(points, n);

    // Initialize clusters
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.coordinates[0] = rand() % 100; // Random centroid
        clusters[i].centroid.coordinates[1] = rand() % 100; // Random centroid
    }

    int iterations = 0;
    Cluster previous_clusters[MAX_CLUSTERS];

    do {
        for (int i = 0; i < k; i++) {
            previous_clusters[i] = clusters[i];
        }

        assign_points_to_clusters(points, n, clusters, k);
        update_centroids(clusters, k);
        iterations++;
    
    } while (!converged(clusters, previous_clusters, k) && iterations < MAX_ITERATIONS);

    printf("Clustering completed after %d iterations.\n", iterations);
    print_clusters(points, n, clusters, k);

    return 0;
}