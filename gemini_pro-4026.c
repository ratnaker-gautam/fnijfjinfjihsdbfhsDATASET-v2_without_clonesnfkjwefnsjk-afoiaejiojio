//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define NUM_CLUSTERS 3  // Number of clusters
#define DATA_SIZE 100  // Number of data points

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int size;
    Point* points;
} Cluster;

// Euclidean distance between two points
double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Assign a point to the nearest cluster
void assign_point(Point* point, Cluster* clusters) {
    double min_distance = INFINITY;
    int min_cluster_index = -1;

    for (int i = 0; i < NUM_CLUSTERS; i++) {
        double dist = distance(*point, clusters[i].centroid);
        if (dist < min_distance) {
            min_distance = dist;
            min_cluster_index = i;
        }
    }

    clusters[min_cluster_index].points[clusters[min_cluster_index].size++] = *point;
}

// Update the centroid of a cluster
void update_centroid(Cluster* cluster) {
    double sum_x = 0;
    double sum_y = 0;

    for (int i = 0; i < cluster->size; i++) {
        sum_x += cluster->points[i].x;
        sum_y += cluster->points[i].y;
    }

    cluster->centroid.x = sum_x / cluster->size;
    cluster->centroid.y = sum_y / cluster->size;
}

// Iterate through the clustering algorithm
void k_means(Point* data, Cluster* clusters) {
    int iter = 0;

    // Initialize clusters with random points
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        clusters[i].centroid.x = rand() % 100;
        clusters[i].centroid.y = rand() % 100;
        clusters[i].size = 0;
        clusters[i].points = malloc(DATA_SIZE * sizeof(Point));
    }

    // Assign points to clusters
    for (int i = 0; i < DATA_SIZE; i++) {
        assign_point(&data[i], clusters);
    }

    while (iter < 100) {
        // Update cluster centroids
        for (int i = 0; i < NUM_CLUSTERS; i++) {
            update_centroid(&clusters[i]);
        }

        // Clear cluster points
        for (int i = 0; i < NUM_CLUSTERS; i++) {
            clusters[i].size = 0;
        }

        // Re-assign points to clusters
        for (int i = 0; i < DATA_SIZE; i++) {
            assign_point(&data[i], clusters);
        }

        iter++;
    }

    // Print the final clusters
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < clusters[i].size; j++) {
            printf("(%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    // Generate random data
    Point data[DATA_SIZE];
    for (int i = 0; i < DATA_SIZE; i++) {
        data[i].x = rand() % 100;
        data[i].y = rand() % 100;
    }

    // Initialize clusters
    Cluster clusters[NUM_CLUSTERS];

    // Run the k-means algorithm
    k_means(data, clusters);

    return 0;
}