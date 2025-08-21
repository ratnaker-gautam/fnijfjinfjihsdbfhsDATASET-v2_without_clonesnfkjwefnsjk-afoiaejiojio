//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define POINTS 10 // Number of data points
#define CLUSTERS 3 // Number of clusters
#define DIM 2 // Dimension of each point

// Structure to represent a point in 2D space
typedef struct {
    double coordinates[DIM];
    int cluster;
} Point;

// Function to calculate the Euclidean distance between two points
double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) +
                pow(a.coordinates[1] - b.coordinates[1], 2));
}

// Function to assign points to the nearest cluster
void assign_clusters(Point *points, Point *centroids) {
    for (int i = 0; i < POINTS; i++) {
        double min_distance = INFINITY;
        for (int j = 0; j < CLUSTERS; j++) {
            double distance = euclidean_distance(points[i], centroids[j]);
            if (distance < min_distance) {
                min_distance = distance;
                points[i].cluster = j;
            }
        }
    }
}

// Function to update centroids based on assigned clusters
void update_centroids(Point *points, Point *centroids) {
    int count[CLUSTERS] = {0};
    // Reset centroids
    for (int j = 0; j < CLUSTERS; j++) {
        centroids[j].coordinates[0] = 0;
        centroids[j].coordinates[1] = 0;
    }

    for (int i = 0; i < POINTS; i++) {
        int cluster = points[i].cluster;
        centroids[cluster].coordinates[0] += points[i].coordinates[0];
        centroids[cluster].coordinates[1] += points[i].coordinates[1];
        count[cluster]++;
    }

    for (int j = 0; j < CLUSTERS; j++) {
        if (count[j] != 0) { // Avoid division by zero
            centroids[j].coordinates[0] /= count[j];
            centroids[j].coordinates[1] /= count[j];
        }
    }
}

// Function to check if centroids have changed
int centroids_changed(Point *old_centroids, Point *new_centroids) {
    for (int i = 0; i < CLUSTERS; i++) {
        if (euclidean_distance(old_centroids[i], new_centroids[i]) != 0) {
            return 1; // Centroids have changed
        }
    }
    return 0; // No change
}

// Main function for K-means clustering
int main() {
    Point points[POINTS] = {
        {{1.0, 2.0}, -1}, {{1.5, 1.8}, -1}, {{5.0, 8.0}, -1},
        {{8.0, 8.0}, -1}, {{1.0, 0.6}, -1}, {{9.0, 11.0}, -1},
        {{8.0, 2.0}, -1}, {{10.0, 2.0}, -1}, {{9.0, 3.0}, -1},
        {{6.0, 8.0}, -1}
    };

    Point centroids[CLUSTERS] = {
        {{1.0, 2.0}, 0}, {{5.0, 5.0}, 1}, {{9.0, 12.0}, 2}
    };

    Point old_centroids[CLUSTERS];

    int iteration = 0;
    do {
        // Store old centroids
        for (int i = 0; i < CLUSTERS; i++) {
            old_centroids[i] = centroids[i];
        }

        // Assign points to nearest clusters
        assign_clusters(points, centroids);

        // Update centroids
        update_centroids(points, centroids);

        iteration++;
    } while (centroids_changed(old_centroids, centroids));

    // Output the results
    printf("Clustering complete after %d iterations.\n", iteration);
    for (int i = 0; i < POINTS; i++) {
        printf("Point (%.2f, %.2f) is in cluster %d\n", 
            points[i].coordinates[0], points[i].coordinates[1], points[i].cluster);
    }

    return 0;
}