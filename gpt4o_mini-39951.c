//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define MAX_ITERATIONS 100
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
    int cluster;
} Point;

typedef struct {
    double coordinates[DIMENSIONS];
    int num_points;
} Centroid;

// Function declarations
void initialize_points(Point points[], int num_points);
void initialize_centroids(Centroid centroids[], int k, Point points[], int num_points);
double distance(Point a, Centroid b);
void assign_clusters(Point points[], Centroid centroids[], int num_points, int k);
void update_centroids(Point points[], Centroid centroids[], int num_points, int k);
int has_converged(Centroid centroids[], Centroid old_centroids[], int k);
void k_means(Point points[], Centroid centroids[], int num_points, int k);
void print_results(Point points[], int num_points, Centroid centroids[], int k);

int main() {
    int num_points = MAX_POINTS;
    int k; // Number of clusters
    Point points[MAX_POINTS];
    Centroid centroids[MAX_CLUSTERS];

    // Seed random number generation
    srand(time(NULL));

    initialize_points(points, num_points);

    // Let user decide the number of clusters
    printf("Enter the number of clusters (1 to %d): ", MAX_CLUSTERS);
    scanf("%d", &k);
    if (k < 1 || k > MAX_CLUSTERS) {
        printf("Invalid number of clusters. Exiting program.\n");
        return 1;
    }

    initialize_centroids(centroids, k, points, num_points);
    
    // Perform K-Means clustering
    k_means(points, centroids, num_points, k);
    
    // Print the results
    print_results(points, num_points, centroids, k);

    return 0;
}

void initialize_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (double)(rand() % 100);
        points[i].coordinates[1] = (double)(rand() % 100);
        points[i].cluster = -1; // Not assigned
    }
}

void initialize_centroids(Centroid centroids[], int k, Point points[], int num_points) {
    for (int i = 0; i < k; i++) {
        centroids[i].coordinates[0] = points[rand() % num_points].coordinates[0];
        centroids[i].coordinates[1] = points[rand() % num_points].coordinates[1];
        centroids[i].num_points = 0; // No points assigned yet
    }
}

double distance(Point a, Centroid b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + pow(a.coordinates[1] - b.coordinates[1], 2));
}

void assign_clusters(Point points[], Centroid centroids[], int num_points, int k) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = distance(points[i], centroids[0]);
        int cluster_index = 0;

        for (int j = 1; j < k; j++) {
            double dist = distance(points[i], centroids[j]);
            if (dist < min_distance) {
                min_distance = dist;
                cluster_index = j;
            }
        }
        points[i].cluster = cluster_index;
    }
}

void update_centroids(Point points[], Centroid centroids[], int num_points, int k) {
    for (int i = 0; i < k; i++) {
        centroids[i].num_points = 0; // Reset count
        centroids[i].coordinates[0] = 0;
        centroids[i].coordinates[1] = 0;
    }

    for (int i = 0; i < num_points; i++) {
        int cluster = points[i].cluster;
        centroids[cluster].coordinates[0] += points[i].coordinates[0];
        centroids[cluster].coordinates[1] += points[i].coordinates[1];
        centroids[cluster].num_points++;
    }

    for (int i = 0; i < k; i++) {
        if (centroids[i].num_points > 0) {
            centroids[i].coordinates[0] /= centroids[i].num_points;
            centroids[i].coordinates[1] /= centroids[i].num_points;
        }
    }
}

int has_converged(Centroid centroids[], Centroid old_centroids[], int k) {
    for (int i = 0; i < k; i++) {
        if (centroids[i].coordinates[0] != old_centroids[i].coordinates[0] ||
            centroids[i].coordinates[1] != old_centroids[i].coordinates[1]) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void k_means(Point points[], Centroid centroids[], int num_points, int k) {
    Centroid old_centroids[MAX_CLUSTERS];
    int iterations = 0;

    do {
        // Save old centroids
        for (int i = 0; i < k; i++) {
            old_centroids[i] = centroids[i];
        }

        // Step 1: Assign clusters
        assign_clusters(points, centroids, num_points, k);

        // Step 2: Update centroids
        update_centroids(points, centroids, num_points, k);

        iterations++;
    } while (!has_converged(centroids, old_centroids, k) && iterations < MAX_ITERATIONS);
}

void print_results(Point points[], int num_points, Centroid centroids[], int k) {
    printf("Cluster assignments:\n");
    for (int i = 0; i < num_points; i++) {
        printf("Point (%.2f, %.2f) is in cluster %d\n", points[i].coordinates[0], points[i].coordinates[1], points[i].cluster);
    }

    printf("\nCentroids:\n");
    for (int i = 0; i < k; i++) {
        printf("Centroid %d: (%.2f, %.2f)\n", i, centroids[i].coordinates[0], centroids[i].coordinates[1]);
    }
}