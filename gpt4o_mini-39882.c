//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_ITERATIONS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

// Function declarations
void initialize_clusters(Cluster clusters[], int k);
void assign_points_to_clusters(Point points[], Cluster clusters[], int num_points, int k);
void update_centroids(Cluster clusters[], int k);
double calculate_distance(Point a, Point b);
void print_clusters(Cluster clusters[], int k);

int main() {
    int num_points, k, iterations = 0;

    // Input the number of points and the number of clusters
    printf("Enter the number of points (star-crossed lovers): ");
    scanf("%d", &num_points);
    printf("Enter the number of clusters (tribes): ");
    scanf("%d", &k);

    Point points[MAX_POINTS];
    Cluster clusters[MAX_POINTS];

    // Generate random points for our two lovers
    for (int i = 0; i < num_points; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    // Initialize the clusters
    initialize_clusters(clusters, k);

    // K-means clustering algorithm
    while (iterations < MAX_ITERATIONS) {
        // Reset number of points in each cluster
        for (int i = 0; i < k; i++) {
            clusters[i].num_points = 0;
        }

        // Assign points to the nearest cluster
        assign_points_to_clusters(points, clusters, num_points, k);

        // Update centroids of each cluster
        update_centroids(clusters, k);
        iterations++;
    }

    // Print the resulting clusters
    print_clusters(clusters, k);
    return 0;
}

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = rand() % 100;
        clusters[i].centroid.y = rand() % 100;
        clusters[i].num_points = 0;
    }
}

void assign_points_to_clusters(Point points[], Cluster clusters[], int num_points, int k) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;

        for (int j = 0; j < k; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        
        // Assign point to closest cluster
        clusters[closest_cluster].points[clusters[closest_cluster].num_points++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }

        if (clusters[i].num_points > 0) {
            clusters[i].centroid.x = sum_x / clusters[i].num_points;
            clusters[i].centroid.y = sum_y / clusters[i].num_points;
        }
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void print_clusters(Cluster clusters[], int k) {
    printf("Resulting Clusters of Love:\n");
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid (%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}