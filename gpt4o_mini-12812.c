//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
    int cluster_id;
} Point;

typedef struct {
    double centroid[DIMENSIONS];
    int num_points;
} Cluster;

// Function to calculate the Euclidean distance between two points
double euclidean_distance(Point *a, Point *b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(b->coordinates[i] - a->coordinates[i], 2);
    }
    return sqrt(sum);
}

// Function to initialize cluster centroids randomly from the points
void initialize_clusters(Cluster *clusters, Point *points, int num_clusters, int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        int random_index = rand() % num_points;
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid[j] = points[random_index].coordinates[j];
        }
        clusters[i].num_points = 0;
    }
}

// Function to assign points to the nearest cluster
void assign_points_to_clusters(Point *points, Cluster *clusters, int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = 0;

        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(&points[i], &clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        points[i].cluster_id = closest_cluster;
        clusters[closest_cluster].num_points++;
    }
}

// Function to update cluster centroids based on assigned points
void update_cluster_centroids(Point *points, Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double sum[DIMENSIONS] = {0.0};
        for (int j = 0; j < MAX_POINTS; j++) {
            if (points[j].cluster_id == i) {
                for (int d = 0; d < DIMENSIONS; d++) {
                    sum[d] += points[j].coordinates[d];
                }
            }
        }
        for (int d = 0; d < DIMENSIONS; d++) {
            if (clusters[i].num_points > 0) {
                clusters[i].centroid[d] = sum[d] / clusters[i].num_points;
            }
        }
        clusters[i].num_points = 0; // Reset for next iteration
    }
}

// Function to check for convergence
int has_converged(Cluster *clusters, Cluster *old_clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (euclidean_distance((Point *)&clusters[i], (Point *)&old_clusters[i]) > 1e-5) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

// Main clustering function implementing the K-means algorithm
void k_means(Point *points, Cluster *clusters, int num_points, int num_clusters) {
    initialize_clusters(clusters, points, num_clusters, num_points);
    Cluster old_clusters[MAX_CLUSTERS];

    while (1) {
        for (int i = 0; i < num_clusters; i++) {
            old_clusters[i] = clusters[i]; // Save old centroids
        }
        assign_points_to_clusters(points, clusters, num_points, num_clusters);
        update_cluster_centroids(points, clusters, num_clusters);

        if (has_converged(clusters, old_clusters, num_clusters)) {
            break; // Exit if converged
        }
    }
}

// Function to print the results
void print_clusters(Point *points, int num_points, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i + 1);
        for (int j = 0; j < num_points; j++) {
            if (points[j].cluster_id == i) {
                printf("\tPoint [%lf, %lf]\n", points[j].coordinates[0], points[j].coordinates[1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    
    Point points[MAX_POINTS];
    int num_points = 20; // Example number of points
    int num_clusters = 3; // Example number of clusters
    
    // Randomly generating points
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = ((double)rand() / RAND_MAX) * 100; 
        points[i].coordinates[1] = ((double)rand() / RAND_MAX) * 100;
        points[i].cluster_id = -1; // Not assigned initially
    }
    
    Cluster clusters[MAX_CLUSTERS];
    k_means(points, clusters, num_points, num_clusters);
    
    print_clusters(points, num_points, num_clusters);
    
    return 0;
}