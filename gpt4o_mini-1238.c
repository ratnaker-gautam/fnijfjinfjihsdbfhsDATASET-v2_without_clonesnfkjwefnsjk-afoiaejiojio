//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define DIMENSIONS 2
#define CLUSTERS 3
#define MAX_ITERATIONS 100

typedef struct {
    double coords[DIMENSIONS];
} Point;

typedef struct {
    Point center;
    int count;
    Point* points[MAX_POINTS];
} Cluster;

// Function to calculate the Euclidean distance between two points.
double euclidean_distance(Point* p1, Point* p2) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(p1->coords[i] - p2->coords[i], 2);
    }
    return sqrt(sum);
}

// Function to initialize random points.
void initialize_points(Point* points, int n) {
    for (int i = 0; i < n; i++) {
        points[i].coords[0] = (double)(rand() % 100);
        points[i].coords[1] = (double)(rand() % 100);
    }
}

// Function to initialize clusters with random centers.
void initialize_clusters(Cluster* clusters, Point* points) {
    for (int i = 0; i < CLUSTERS; i++) {
        clusters[i].center = points[rand() % MAX_POINTS];
        clusters[i].count = 0;
    }
}

// Assign each point to the nearest cluster.
void assign_points_to_clusters(Point* points, Cluster* clusters, int n) {
    for (int i = 0; i < CLUSTERS; i++){
        clusters[i].count = 0; // Reset cluster counts
    }

    for (int i = 0; i < n; i++) {
        double min_dist = INFINITY;
        int cluster_index = 0;
        for (int j = 0; j < CLUSTERS; j++) {
            double dist = euclidean_distance(&points[i], &clusters[j].center);
            if (dist < min_dist) {
                min_dist = dist;
                cluster_index = j;
            }
        }
        clusters[cluster_index].points[clusters[cluster_index].count++] = &points[i];
    }
}

// Update cluster centers based on assigned points.
void update_cluster_centers(Cluster* clusters) {
    for (int i = 0; i < CLUSTERS; i++) {
        if (clusters[i].count == 0) continue; // Skip empty clusters
        for (int j = 0; j < DIMENSIONS; j++) {
            double sum = 0.0;
            for (int k = 0; k < clusters[i].count; k++) {
                sum += clusters[i].points[k]->coords[j];
            }
            clusters[i].center.coords[j] = sum / clusters[i].count;
        }
    }
}

// Print the points and their clusters.
void print_clusters(Cluster* clusters) {
    for (int i = 0; i < CLUSTERS; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("  Center: (%.2f, %.2f)\n", clusters[i].center.coords[0], clusters[i].center.coords[1]);
        printf("  Points:\n");
        for (int j = 0; j < clusters[i].count; j++) {
            printf("    (%.2f, %.2f)\n", clusters[i].points[j]->coords[0], clusters[i].points[j]->coords[1]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Point points[MAX_POINTS];
    initialize_points(points, MAX_POINTS);

    Cluster clusters[CLUSTERS];
    initialize_clusters(clusters, points);

    printf("Initial Points:\n");
    for (int i = 0; i < MAX_POINTS; i++) {
        printf("(%.2f, %.2f)\n", points[i].coords[0], points[i].coords[1]);
    }
    printf("\n");

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        assign_points_to_clusters(points, clusters, MAX_POINTS);
        update_cluster_centers(clusters);
    }

    printf("\nFinal Clusters:\n");
    print_clusters(clusters);

    return 0;
}