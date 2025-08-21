//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

double calculate_distance(Point a, Point b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += (a.coordinates[i] - b.coordinates[i]) * (a.coordinates[i] - b.coordinates[i]);
    }
    return sqrt(sum);
}

void calculate_centroid(Cluster *cluster) {
    for (int i = 0; i < DIMENSIONS; i++) {
        cluster->centroid.coordinates[i] = 0;
    }
    for (int i = 0; i < cluster->point_count; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            cluster->centroid.coordinates[j] += cluster->points[i].coordinates[j];
        }
    }
    for (int i = 0; i < DIMENSIONS; i++) {
        cluster->centroid.coordinates[i] /= cluster->point_count;
    }
}

void initialize_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[rand() % num_points];
        clusters[i].point_count = 0;
    }
}

int assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    int changes = 0;
    for (int i = 0; i < num_points; i++) {
        double min_distance = INT_MAX;
        int closest_cluster = -1;
        for (int j = 0; j < num_clusters; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        if (closest_cluster != -1) {
            clusters[closest_cluster].points[clusters[closest_cluster].point_count++] = points[i];
            changes++;
        }
    }
    return changes;
}

void kmeans_clustering(Point points[], int num_points, int num_clusters) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, num_clusters, points, num_points);

    int iteration = 0;
    while (iteration < 100) {
        for (int i = 0; i < num_clusters; i++) {
            clusters[i].point_count = 0; // Reset point count
        }

        int changes = assign_points_to_clusters(points, num_points, clusters, num_clusters);
        
        for (int i = 0; i < num_clusters; i++) {
            calculate_centroid(&clusters[i]);
        }

        if (changes == 0) {
            break; // No changes means convergence has been reached
        }

        iteration++;
    }

    // Output final cluster centroids
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d centroid: (%lf, %lf)\n", 
            i + 1, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
    }
}

int main() {
    Point points[MAX_POINTS];
    int num_points = 10;
    int num_clusters = 3;

    // Randomly generate points
    srand(time(NULL));
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (double)(rand() % 100);
        points[i].coordinates[1] = (double)(rand() % 100);
        printf("Point %d: (%lf, %lf)\n", i + 1, points[i].coordinates[0], points[i].coordinates[1]);
    }

    kmeans_clustering(points, num_points, num_clusters);
    return 0;
}