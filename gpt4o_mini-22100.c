//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coords[DIMENSIONS]; // Coordinates of the point
    int cluster_id;            // Cluster this point belongs to
} Point;

typedef struct {
    double centroid[DIMENSIONS]; // Centroid of the cluster
    int num_points;              // Number of points in the cluster
} Cluster;

void initialize_points(Point points[], int num_points) {
    srand(time(NULL));
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coords[j] = ((double)rand() / RAND_MAX) * 100; // Random coordinates between 0 and 100
        }
        points[i].cluster_id = -1; // Not assigned to any cluster yet
    }
}

void print_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        printf("Point %d: (", i);
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%.2f", points[i].coords[j]);
            if (j < DIMENSIONS - 1) printf(", ");
        }
        printf(") - Cluster: %d\n", points[i].cluster_id);
    }
}

double euclidean_distance(double a[], double b[]) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += (a[i] - b[i]) * (a[i] - b[i]);
    }
    return sqrt(sum);
}

void assign_points_to_clusters(Point points[], Cluster clusters[], int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;
        
        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i].coords, clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        points[i].cluster_id = closest_cluster;
    }
}

void update_centroids(Point points[], Cluster clusters[], int num_points, int num_clusters) {
    for (int j = 0; j < num_clusters; j++) {
        for (int k = 0; k < DIMENSIONS; k++) {
            clusters[j].centroid[k] = 0.0;
        }
        clusters[j].num_points = 0;
    }

    for (int i = 0; i < num_points; i++) {
        int cluster_id = points[i].cluster_id;
        clusters[cluster_id].num_points++;
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[cluster_id].centroid[j] += points[i].coords[j];
        }
    }

    for (int j = 0; j < num_clusters; j++) {
        if (clusters[j].num_points > 0) {
            for (int k = 0; k < DIMENSIONS; k++) {
                clusters[j].centroid[k] /= clusters[j].num_points; // Average to find new centroid
            }
        }
    }
}

int main() {
    int num_points = 20; // Number of points to cluster
    int num_clusters = 3; // Number of clusters

    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    initialize_points(points, num_points);

    // Initial random cluster centroids
    for (int i = 0; i < num_clusters; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid[j] = ((double)rand() / RAND_MAX) * 100; // Randomly assign centroids
        }
    }

    int changed = 1; // To track if clusters have changed
    while (changed) {
        changed = 0;

        assign_points_to_clusters(points, clusters, num_points, num_clusters);
        for (int i = 0; i < num_points; i++) {
            for (int j = 0; j < num_clusters; j++) {
                clusters[j].centroid[j] = points[i].coords[j];
            }
        }

        update_centroids(points, clusters, num_points, num_clusters);

        printf("Updated Cluster Centroids:\n");
        for (int j = 0; j < num_clusters; j++) {
            printf("Cluster %d: (", j);
            for (int k = 0; k < DIMENSIONS; k++) {
                printf("%.2f", clusters[j].centroid[k]);
                if (k < DIMENSIONS - 1) printf(", ");
            }
            printf(") | Points in Cluster: %d\n", clusters[j].num_points);
        }
        printf("\n");
    }

    printf("Final Clustering Result:\n");
    print_points(points, num_points);

    return 0;
}