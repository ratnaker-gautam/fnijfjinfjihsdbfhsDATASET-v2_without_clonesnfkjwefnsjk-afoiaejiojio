//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
    int cluster_id;
} Point;

typedef struct {
    double centroid[DIMENSIONS];
    int points_count;
} Cluster;

// Function to initialize points randomly
void initialize_points(Point points[], int num_points) {
    srand(time(0));  // Seeds the random number generator
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = rand() % 100; // Random x coordinate
        points[i].coordinates[1] = rand() % 100; // Random y coordinate
        points[i].cluster_id = -1; // Initially no cluster assigned
        printf("OMG! Point %d initialized at (%lf, %lf)!\n", i, points[i].coordinates[0], points[i].coordinates[1]);
    }
}

// Function to calculate the Euclidean distance
double euclidean_distance(Point a, Cluster b) {
    double distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += pow(a.coordinates[i] - b.centroid[i], 2);
    }
    return sqrt(distance);
}

// Function to assign points to the closest cluster
void assign_clusters(Point points[], Cluster clusters[], int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;
        
        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], clusters[j]);
            printf("Whoa! Point %d distance to Cluster %d is %lf!\n", i, j, distance);
            
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        
        points[i].cluster_id = closest_cluster;
        printf("Yikes! Point %d assigned to Cluster %d.\n", i, closest_cluster);
    }
}

// Function to update cluster centroids
void update_centroids(Point points[], Cluster clusters[], int num_points, int num_clusters) {
    for (int j = 0; j < num_clusters; j++) {
        clusters[j].points_count = 0; // Reset count
        
        for (int i = 0; i < DIMENSIONS; i++) {
            clusters[j].centroid[i] = 0; // Reset centroid
        }
    }

    // Calculating new centroids
    for (int i = 0; i < num_points; i++) {
        int cluster_id = points[i].cluster_id;
        clusters[cluster_id].points_count++;

        for (int d = 0; d < DIMENSIONS; d++) {
            clusters[cluster_id].centroid[d] += points[i].coordinates[d];
        }
    }
    
    for (int j = 0; j < num_clusters; j++) {
        if (clusters[j].points_count > 0) {
            for (int d = 0; d < DIMENSIONS; d++) {
                clusters[j].centroid[d] /= clusters[j].points_count; // Average
            }
            printf("Phew! New centroid for Cluster %d is (%lf, %lf).\n", j, clusters[j].centroid[0], clusters[j].centroid[1]);
        } else {
            printf("Oops! No points assigned to Cluster %d. Centroid remains unchanged.\n", j);
        }
    }
}

// Main logic for K-means clustering
int main() {
    int num_points = 10;
    int num_clusters = 3;

    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    // Initialize points
    initialize_points(points, num_points);

    // Randomly initialize centroids
    for (int j = 0; j < num_clusters; j++) {
        clusters[j].centroid[0] = rand() % 100;
        clusters[j].centroid[1] = rand() % 100;
        printf("Whoa! Cluster %d centroid initialized at (%lf, %lf).\n", j, clusters[j].centroid[0], clusters[j].centroid[1]);
    }
    
    // K-means algorithm
    for (int iteration = 0; iteration < 10; iteration++) { // Maximum of 10 iterations
        printf("Iteration %d: Let's do this! Crank up the clustering!\n", iteration + 1);
        assign_clusters(points, clusters, num_points, num_clusters);
        update_centroids(points, clusters, num_points, num_clusters);
    }

    printf("Final cluster assignments:\n");
    for (int i = 0; i < num_points; i++) {
        printf("Eureka! Point %d is in Cluster %d.\n", i, points[i].cluster_id);
    }

    return 0;
}