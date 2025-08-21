//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define THRESHOLD 0.001

typedef struct {
    double coords[DIMENSIONS];
} Point;

typedef struct {
    Point center;
    Point *points;
    int num_points;
} Cluster;

double euclidean_distance(Point *p1, Point *p2) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(p2->coords[i] - p1->coords[i], 2);
    }
    return sqrt(sum);
}

void initialize_points(Point *points, int num_points) {
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coords[j] = (double)(rand() % 100) / 100.0 * 100; // Random values between 0 and 100
        }
    }
}

void initialize_clusters(Cluster *clusters, Point *points, int num_clusters, int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].center = points[rand() % num_points]; // Randomly select initial cluster centers
        clusters[i].points = (Point *)malloc(num_points * sizeof(Point));
        clusters[i].num_points = 0;
    }
}

void assign_points_to_clusters(Point *points, Cluster *clusters, int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = 0;

        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(&points[i], &clusters[j].center);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].num_points++] = points[i];
    }
}

void update_cluster_centers(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double sum[DIMENSIONS] = {0};
        for (int j = 0; j < clusters[i].num_points; j++) {
            for (int d = 0; d < DIMENSIONS; d++) {
                sum[d] += clusters[i].points[j].coords[d];
            }
        }

        if (clusters[i].num_points > 0) {
            for (int d = 0; d < DIMENSIONS; d++) {
                clusters[i].center.coords[d] = sum[d] / clusters[i].num_points;
            }
        }
    }
}

int has_converged(Cluster *clusters, Cluster *previous_clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (euclidean_distance(&clusters[i].center, &previous_clusters[i].center) > THRESHOLD) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void free_clusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        free(clusters[i].points);
    }
}

int main() {
    srand(time(NULL));
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    int num_points = 50; // Number of points to cluster
    int num_clusters = 3; // Number of clusters to form

    // Step 1: Initialize points
    initialize_points(points, num_points);

    // Step 2: Initialize clusters
    initialize_clusters(clusters, points, num_clusters, num_points);

    // Step 3: K-Means Clustering algorithm
    int converged = 0;
    Cluster previous_clusters[MAX_CLUSTERS];

    while (!converged) {
        // Store previous cluster centers
        for (int i = 0; i < num_clusters; i++) {
            previous_clusters[i] = clusters[i];
            clusters[i].num_points = 0;
        }

        // Step 4: Assign points to the nearest cluster
        assign_points_to_clusters(points, clusters, num_points, num_clusters);

        // Step 5: Update cluster centers
        update_cluster_centers(clusters, num_clusters);

        // Step 6: Check for convergence
        converged = has_converged(clusters, previous_clusters, num_clusters);
    }

    // Output the results
    printf("Cluster Centers:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d Center: (%.2f, %.2f)\n", i + 1, clusters[i].center.coords[0], clusters[i].center.coords[1]);
    }

    // Free dynamically allocated memory
    free_clusters(clusters, num_clusters);

    return 0;
}