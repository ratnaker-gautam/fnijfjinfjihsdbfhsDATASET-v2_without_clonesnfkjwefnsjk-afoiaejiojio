//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_POINTS 100  // Number of data points
#define NUM_CLUSTERS 3  // Number of clusters
#define MAX_ITERATIONS 100  // Max iterations for K-means

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point center;
    Point points[NUM_POINTS];
    int num_points;
} Cluster;

// Function to calculate the Euclidean distance between two points
double euclidean_distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Function to initialize clusters with random points
void initialize_clusters(Cluster clusters[], Point points[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].center = points[rand() % NUM_POINTS];
        clusters[i].num_points = 0;
    }
}

// Function to assign points to the nearest cluster
void assign_points_to_clusters(Cluster clusters[], Point points[], int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int assigned_cluster = -1;
        
        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], clusters[j].center);
            if (distance < min_distance) {
                min_distance = distance;
                assigned_cluster = j;
            }
        }
        
        clusters[assigned_cluster].points[clusters[assigned_cluster].num_points] = points[i];
        clusters[assigned_cluster].num_points++;
    }
}

// Function to update cluster centers based on assigned points
void update_cluster_centers(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        Point new_center = {0, 0};
        if (clusters[i].num_points > 0) {
            for (int j = 0; j < clusters[i].num_points; j++) {
                new_center.x += clusters[i].points[j].x;
                new_center.y += clusters[i].points[j].y;
            }
            new_center.x /= clusters[i].num_points;
            new_center.y /= clusters[i].num_points;
        }
        clusters[i].center = new_center;
    }
}

// Function to run K-means clustering
void k_means_clustering(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    initialize_clusters(clusters, points, num_clusters);
    
    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        // Reset points in each cluster
        for (int i = 0; i < num_clusters; i++) {
            clusters[i].num_points = 0;
        }

        // Assign points to clusters
        assign_points_to_clusters(clusters, points, num_points, num_clusters);

        // Update cluster centers
        update_cluster_centers(clusters, num_clusters);
    }
}

// Function to print the results
void print_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Center: (%.2f, %.2f) - Points:\n", i + 1, clusters[i].center.x, clusters[i].center.y);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("    (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}

int main() {
    srand(time(NULL));
    Point points[NUM_POINTS];
    Cluster clusters[NUM_CLUSTERS];

    // Randomly generate points
    for (int i = 0; i < NUM_POINTS; i++) {
        points[i].x = (double)(rand() % 100);
        points[i].y = (double)(rand() % 100);
    }

    // Perform K-means clustering
    k_means_clustering(points, NUM_POINTS, clusters, NUM_CLUSTERS);

    // Print the results
    print_clusters(clusters, NUM_CLUSTERS);

    return 0;
}