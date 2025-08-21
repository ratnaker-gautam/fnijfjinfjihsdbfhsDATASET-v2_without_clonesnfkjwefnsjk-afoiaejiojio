//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coords[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int points_count;
} Cluster;

void initialize_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coords[0] = rand() % 100; // X coordinate
        points[i].coords[1] = rand() % 100; // Y coordinate
    }
}

void initialize_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[rand() % num_points]; // randomly select a point as centroid
        clusters[i].points_count = 0;
    }
}

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.coords[0] - b.coords[0], 2) + pow(a.coords[1] - b.coords[1], 2));
}

int assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    int reassigned = 0;

    for (int i = 0; i < num_points; i++) {
        int closest_cluster = 0;
        double min_distance = euclidean_distance(points[i], clusters[0].centroid);
        
        for (int j = 1; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        
        if (clusters[closest_cluster].points_count < MAX_POINTS) {
            clusters[closest_cluster].points[clusters[closest_cluster].points_count++] = points[i];
            reassigned++;
        }
    }

    return reassigned;
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].points_count > 0) {
            clusters[i].centroid.coords[0] = 0;
            clusters[i].centroid.coords[1] = 0;
            for (int j = 0; j < clusters[i].points_count; j++) {
                clusters[i].centroid.coords[0] += clusters[i].points[j].coords[0];
                clusters[i].centroid.coords[1] += clusters[i].points[j].coords[1];
            }
            clusters[i].centroid.coords[0] /= clusters[i].points_count;
            clusters[i].centroid.coords[1] /= clusters[i].points_count;
        }
    }
}

void clear_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].points_count = 0; // Reset point count for clusters
    }
}

void print_results(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        printf("Centroid: (%.2f, %.2f)\n", clusters[i].centroid.coords[0], clusters[i].centroid.coords[1]);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].points_count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].coords[0], clusters[i].points[j].coords[1]);
        }
        printf("\n");
    }
}

int main() {
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int num_points = 30;
    int num_clusters = 3;

    srand(time(NULL));

    initialize_points(points, num_points);
    initialize_clusters(clusters, num_clusters, points, num_points);

    int has_converged = 0;
    
    while (!has_converged) {
        clear_clusters(clusters, num_clusters);

        int reassigned = assign_points_to_clusters(points, num_points, clusters, num_clusters);
        update_centroids(clusters, num_clusters);

        // If no points were reassigned, the clusters have converged
        has_converged = (reassigned == 0);
    }

    print_results(clusters, num_clusters);
    
    return 0;
}