//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the data point struct
typedef struct {
    double x;
    double y;
} point;

// Define the cluster struct
typedef struct {
    int num_points;
    point* points;
} cluster;

// Function to calculate the distance between two points
double distance(point p1, point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

// Function to calculate the centroid of a cluster
point centroid(cluster c) {
    point centroid;
    centroid.x = 0;
    centroid.y = 0;
    for (int i = 0; i < c.num_points; i++) {
        centroid.x += c.points[i].x;
        centroid.y += c.points[i].y;
    }
    centroid.x /= c.num_points;
    centroid.y /= c.num_points;
    return centroid;
}

// Function to assign a point to a cluster
void assign_point(point p, cluster* clusters, int num_clusters) {
    double min_distance = INFINITY;
    int min_cluster = -1;
    for (int i = 0; i < num_clusters; i++) {
        double distance_to_centroid = distance(p, centroid(clusters[i]));
        if (distance_to_centroid < min_distance) {
            min_distance = distance_to_centroid;
            min_cluster = i;
        }
    }
    clusters[min_cluster].points[clusters[min_cluster].num_points] = p;
    clusters[min_cluster].num_points++;
}

// Function to initialize the clusters
void initialize_clusters(point* points, int num_points, int num_clusters, cluster* clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].num_points = 0;
        clusters[i].points = malloc(sizeof(point) * num_points);
    }
    for (int i = 0; i < num_points; i++) {
        assign_point(points[i], clusters, num_clusters);
    }
}

// Function to update the clusters
void update_clusters(cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].points = realloc(clusters[i].points, sizeof(point) * clusters[i].num_points);
    }
    for (int i = 0; i < num_clusters; i++) {
        point new_centroid = centroid(clusters[i]);
        for (int j = 0; j < clusters[i].num_points; j++) {
            clusters[i].points[j] = new_centroid;
        }
    }
}

// Function to print the clusters
void print_clusters(cluster* clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Define the points
    point points[] = {{1, 2}, {3, 4}, {5, 6}, {7, 8}, {9, 10}};
    int num_points = sizeof(points) / sizeof(points[0]);

    // Define the number of clusters
    int num_clusters = 3;

    // Initialize the clusters
    cluster clusters[num_clusters];
    initialize_clusters(points, num_points, num_clusters, clusters);

    // Update the clusters
    update_clusters(clusters, num_clusters);

    // Print the clusters
    print_clusters(clusters, num_clusters);

    return 0;
}