//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

// Point structure
typedef struct {
    double x;
    double y;
} Point;

// Cluster structure
typedef struct {
    Point centroid;
    int num_points;
    Point* points;
} Cluster;

// Function to calculate the Euclidean distance between two points
double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Function to initialize a cluster
void init_cluster(Cluster* cluster, Point centroid) {
    cluster->centroid = centroid;
    cluster->num_points = 0;
    cluster->points = (Point*)malloc(sizeof(Point) * MAX_POINTS);
}

// Function to add a point to a cluster
void add_point(Cluster* cluster, Point point) {
    cluster->points[cluster->num_points] = point;
    cluster->num_points++;
}

// Function to calculate the centroid of a cluster
void calculate_centroid(Cluster* cluster) {
    double sum_x = 0;
    double sum_y = 0;
    for (int i = 0; i < cluster->num_points; i++) {
        sum_x += cluster->points[i].x;
        sum_y += cluster->points[i].y;
    }
    cluster->centroid.x = sum_x / cluster->num_points;
    cluster->centroid.y = sum_y / cluster->num_points;
}

// Function to assign points to clusters
void assign_points(Point* points, int num_points, Cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;
        for (int j = 0; j < num_clusters; j++) {
            double distance_to_cluster = distance(points[i], clusters[j].centroid);
            if (distance_to_cluster < min_distance) {
                min_distance = distance_to_cluster;
                closest_cluster = j;
            }
        }
        add_point(&clusters[closest_cluster], points[i]);
    }
}

// Function to update the centroids of the clusters
void update_centroids(Cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        calculate_centroid(&clusters[i]);
    }
}

// Function to print the clusters
void print_clusters(Cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("Centroid: (%f, %f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the points
    Point points[] = {
        {1.0, 1.0},
        {1.5, 2.0},
        {3.0, 4.0},
        {5.0, 7.0},
        {3.5, 5.0},
        {4.5, 6.0},
        {6.0, 8.0},
        {8.0, 10.0},
        {9.0, 12.0},
        {10.0, 14.0}
    };
    int num_points = sizeof(points) / sizeof(points[0]);

    // Initialize the clusters
    Cluster clusters[MAX_CLUSTERS];
    int num_clusters = 3;
    for (int i = 0; i < num_clusters; i++) {
        init_cluster(&clusters[i], points[i]);
    }

    // Assign the points to the clusters
    assign_points(points, num_points, clusters, num_clusters);

    // Update the centroids of the clusters
    update_centroids(clusters, num_clusters);

    // Print the clusters
    print_clusters(clusters, num_clusters);

    return 0;
}