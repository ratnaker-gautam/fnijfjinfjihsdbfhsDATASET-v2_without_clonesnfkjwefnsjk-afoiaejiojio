//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: peaceful
/* A tranquil journey through the realm of clustering */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Coordinates of our serene data points
typedef struct {
    double x;
    double y;
} Point;

// A serene cluster, a gathering of points
typedef struct {
    Point centroid;  // The tranquil center of our cluster
    int num_points;  // The number of points embracing our cluster
} Cluster;

// Tranquil functions to measure distances
double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// A gentle breeze carrying our points to their clusters
void assign_to_clusters(Point* data, int num_points, Cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;
        for (int j = 0; j < num_clusters; j++) {
            double new_distance = distance(data[i], clusters[j].centroid);
            if (new_distance < min_distance) {
                min_distance = new_distance;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].num_points++;
    }
}

// A murmuring stream, recalculating cluster centroids
void update_centroids(Point* data, int num_points, Cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;
        for (int j = 0; j < num_points; j++) {
            if (distance(data[j], clusters[i].centroid) < INFINITY) {
                clusters[i].centroid.x += data[j].x;
                clusters[i].centroid.y += data[j].y;
            }
        }
        clusters[i].centroid.x /= clusters[i].num_points;
        clusters[i].centroid.y /= clusters[i].num_points;
    }
}

// A gentle whisper, calming our clusters
int has_converged(Cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].num_points == 0) {
            return 0;
        }
    }
    return 1;
}

// A serene display of our clustered points
void print_clusters(Cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("  Centroid: (%lf, %lf)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("  Number of points: %d\n", clusters[i].num_points);
    }
}

int main() {
    // Our tranquil data points
    Point data[] = {
        {1.0, 2.0}, {3.0, 4.0}, {5.0, 6.0},
        {7.0, 8.0}, {9.0, 10.0}, {11.0, 12.0}
    };
    int num_points = sizeof(data) / sizeof(data[0]);

    // Our clusters, serene and waiting
    const int num_clusters = 3;
    Cluster clusters[num_clusters];
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid.x = 0.0;
        clusters[i].centroid.y = 0.0;
        clusters[i].num_points = 0;
    }

    // A gentle breeze, assigning points to clusters
    assign_to_clusters(data, num_points, clusters, num_clusters);

    // A murmuring stream, recalculating cluster centroids
    int converged = 0;
    while (!converged) {
        update_centroids(data, num_points, clusters, num_clusters);
        assign_to_clusters(data, num_points, clusters, num_clusters);
        converged = has_converged(clusters, num_clusters);
    }

    // A gentle whisper, calming our clusters
    print_clusters(clusters, num_clusters);

    return 0;
}