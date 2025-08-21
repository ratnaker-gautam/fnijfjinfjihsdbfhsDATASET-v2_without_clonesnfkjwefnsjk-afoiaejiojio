//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int count;
} Cluster;

void generate_random_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coordinates[j] = rand() % 100; // Generate random coordinates between 0 and 99
        }
    }
}

void initialize_clusters(Cluster clusters[], int k, Point points[], int num_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % num_points]; // Randomly select points as initial centroids
        clusters[i].count = 0;
    }
}

double calculate_distance(Point a, Point b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(sum);
}

int assign_points_to_clusters(Point points[], Cluster clusters[], int num_points, int k) {
    int assignments[MAX_POINTS]; // To store which cluster each point belongs to
    int changed = 0;

    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < k; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        if (assignments[i] != cluster_index) {
            changed = 1; // Mark that a change occurred
            assignments[i] = cluster_index;
            clusters[cluster_index].count++;
        }
    }

    return changed;
}

void update_centroids(Cluster clusters[], Point points[], int k) {
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid.coordinates[j] = 0.0; // Reset coordinates for the new centroid
        }
    }

    for (int i = 0; i < k; i++) {
        if (clusters[i].count > 0) {
            for (int j = 0; j < DIMENSIONS; j++) {
                clusters[i].centroid.coordinates[j] /= clusters[i].count;
            }
        }
    }
}

void kmeans_clustering(Point points[], int num_points, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k, points, num_points);

    int iterations = 0;
    while (iterations < MAX_ITERATIONS) {
        for (int i = 0; i < k; i++) {
            clusters[i].count = 0; // Reset counts before each iteration
        }

        if (!assign_points_to_clusters(points, clusters, num_points, k)) {
            break; // No points changed clusters, exit loop
        }

        update_centroids(clusters, points, k);
        iterations++;
    }

    // Print final clusters and centroids
    for (int i = 0; i < k; i++) {
        printf("Cluster %d centroid: (%f, %f)\n", i, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Point points[MAX_POINTS];
    int num_points = 20; // Sample points

    generate_random_points(points, num_points);
    int k = 3; // Number of clusters

    printf("Generated Points:\n");
    for (int i = 0; i < num_points; i++) {
        printf("Point %d: (%f, %f)\n", i, points[i].coordinates[0], points[i].coordinates[1]);
    }

    kmeans_clustering(points, num_points, k);
    
    return 0;
}