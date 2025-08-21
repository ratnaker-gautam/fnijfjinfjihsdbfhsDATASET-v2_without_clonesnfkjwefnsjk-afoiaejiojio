//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.001

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int points_count;
    Point points[MAX_POINTS];
} Cluster;

// Function prototypes
void generate_random_points(Point points[], int count);
void initialize_clusters(Cluster clusters[], Point points[], int cluster_count);
void assign_points_to_clusters(Point points[], int point_count, Cluster clusters[], int cluster_count);
void update_centroids(Cluster clusters[], int cluster_count);
double euclidean_distance(Point a, Point b);
int has_converged(Cluster clusters[], Cluster previous_clusters[], int cluster_count);
void print_results(Cluster clusters[], int cluster_count, const char *filename);

int main() {
    int num_points = 20; // Number of random points
    int num_clusters = 3; // Number of clusters
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    // Step 1: Generate random points
    generate_random_points(points, num_points);

    // Step 2: Initialize clusters
    initialize_clusters(clusters, points, num_clusters);

    // Step 3: K-means clustering
    int iterations = 0;
    Cluster previous_clusters[MAX_CLUSTERS];
    
    do {
        // Save previous cluster state
        for (int i = 0; i < num_clusters; i++) {
            previous_clusters[i] = clusters[i];
        }

        // Assign points to the closest cluster
        assign_points_to_clusters(points, num_points, clusters, num_clusters);
        
        // Update centroids of each cluster
        update_centroids(clusters, num_clusters);

        iterations++;
        
    } while (!has_converged(clusters, previous_clusters, num_clusters) && iterations < MAX_ITERATIONS);

    // Step 4: Print results
    print_results(clusters, num_clusters, "clusters_output.txt");

    return 0;
}

void generate_random_points(Point points[], int count) {
    for (int i = 0; i < count; i++) {
        points[i].coordinates[0] = (double)(rand() % 100);
        points[i].coordinates[1] = (double)(rand() % 100);
    }
}

void initialize_clusters(Cluster clusters[], Point points[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        clusters[i].centroid = points[i];
        clusters[i].points_count = 0;
    }
}

void assign_points_to_clusters(Point points[], int point_count, Cluster clusters[], int cluster_count) {
    for (int i = 0; i < point_count; i++) {
        double min_distance = INFINITY;
        int nearest_cluster = -1;

        for (int j = 0; j < cluster_count; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                nearest_cluster = j;
            }
        }

        clusters[nearest_cluster].points[clusters[nearest_cluster].points_count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        double sum_x = 0;
        double sum_y = 0;
        clusters[i].points_count = 0; // Reset points count for the next iteration

        for (int j = 0; j < MAX_POINTS; j++) {
            if (clusters[i].points[j].coordinates[0] != 0 || clusters[i].points[j].coordinates[1] != 0) {
                sum_x += clusters[i].points[j].coordinates[0];
                sum_y += clusters[i].points[j].coordinates[1];
                clusters[i].points_count++;
            }
        }

        if (clusters[i].points_count > 0) {
            clusters[i].centroid.coordinates[0] = sum_x / clusters[i].points_count;
            clusters[i].centroid.coordinates[1] = sum_y / clusters[i].points_count;
        }
    }
}

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + pow(a.coordinates[1] - b.coordinates[1], 2));
}

int has_converged(Cluster clusters[], Cluster previous_clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        if (euclidean_distance(clusters[i].centroid, previous_clusters[i].centroid) > THRESHOLD) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void print_results(Cluster clusters[], int cluster_count, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    for (int i = 0; i < cluster_count; i++) {
        fprintf(fp, "Cluster %d: Centroid at (%lf, %lf)\n", i + 1, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        fprintf(fp, "Points:\n");
        
        for (int j = 0; j < MAX_POINTS; j++) {
            if (clusters[i].points[j].coordinates[0] != 0 || clusters[i].points[j].coordinates[1] != 0) {
                fprintf(fp, "(%lf, %lf)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
            }
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}