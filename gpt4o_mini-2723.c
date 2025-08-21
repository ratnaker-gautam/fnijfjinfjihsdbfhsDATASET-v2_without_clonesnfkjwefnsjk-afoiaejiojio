//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

void initialize_points(Point points[], int num_points);
void initialize_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points);
double euclidean_distance(Point a, Point b);
void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters);
void update_centroids(Cluster clusters[], int num_clusters);
int all_clusters_are_equal(Cluster clusters[], int num_clusters);
void kmeans(Point points[], int num_points, Cluster clusters[], int num_clusters, int max_iterations);

int main() {
    srand(time(NULL)); // Seed the random number generator

    Point points[MAX_POINTS];
    int num_points = 20;        // Number of data points
    int num_clusters = 3;       // Number of clusters
    int max_iterations = 100;   // Maximum iterations

    Cluster clusters[MAX_CLUSTERS];

    initialize_points(points, num_points);
    initialize_clusters(clusters, num_clusters, points, num_points);
    
    printf("Initial Points:\n");
    for (int i = 0; i < num_points; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i, points[i].coordinates[0], points[i].coordinates[1]);
    }

    kmeans(points, num_points, clusters, num_clusters, max_iterations);

    printf("\nResulting Clusters:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Centroid (%.2f, %.2f) with points:\n", i, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("    Point %d: (%.2f, %.2f)\n", j, clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
    }

    return 0;
}

void initialize_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (rand() % 100) / 10.0; // Random x between 0 and 10
        points[i].coordinates[1] = (rand() % 100) / 10.0; // Random y between 0 and 10
    }
}

void initialize_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[i]; // Seed centroids with first num_clusters points
        clusters[i].num_points = 0;
    }
}

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + pow(a.coordinates[1] - b.coordinates[1], 2));
}

void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].num_points = 0; // Reset cluster point count
    }

    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int min_index = 0;

        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                min_index = j;
            }
        }

        clusters[min_index].points[clusters[min_index].num_points++] = points[i]; // Assign point to cluster
    }
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].num_points == 0) continue; // skip empty clusters
        
        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].coordinates[0];
            sum_y += clusters[i].points[j].coordinates[1];
        }
        clusters[i].centroid.coordinates[0] = sum_x / clusters[i].num_points; // Update centroid x
        clusters[i].centroid.coordinates[1] = sum_y / clusters[i].num_points; // Update centroid y
    }
}

int all_clusters_are_equal(Cluster clusters[], int num_clusters) {
    for (int i = 1; i < num_clusters; i++) {
        if (clusters[i].centroid.coordinates[0] != clusters[i - 1].centroid.coordinates[0] ||
            clusters[i].centroid.coordinates[1] != clusters[i - 1].centroid.coordinates[1]) {
            return 0; // Not all equal
        }
    }
    return 1; // All equal
}

void kmeans(Point points[], int num_points, Cluster clusters[], int num_clusters, int max_iterations) {
    for (int iteration = 0; iteration < max_iterations; iteration++) {
        assign_points_to_clusters(points, num_points, clusters, num_clusters);
        update_centroids(clusters, num_clusters);

        if (all_clusters_are_equal(clusters, num_clusters)) {
            printf("Converged after %d iterations.\n", iteration + 1);
            break;
        }
    }
}