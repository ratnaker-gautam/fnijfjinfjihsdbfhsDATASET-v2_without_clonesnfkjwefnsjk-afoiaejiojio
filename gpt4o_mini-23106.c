//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Declarations for our noble knight, the merchant, and their arts
#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

struct Point {
    double coordinates[DIMENSIONS];
};

struct Cluster {
    struct Point centroid;
    struct Point members[MAX_POINTS];
    int member_count;
};

// Prototypes for the grand functions
void initialize_points(struct Point points[], int num_points);
void kmeans_clustering(struct Point points[], int num_points, struct Cluster clusters[], int k);
double distance(struct Point a, struct Point b);
void calculate_centroids(struct Cluster clusters[], int k);
int find_nearest_cluster(struct Point point, struct Cluster clusters[], int k);
void print_clusters(struct Cluster clusters[], int k);

int main() {
    // Our noble warriors – points of land in the realm
    struct Point points[MAX_POINTS];
    struct Cluster clusters[MAX_CLUSTERS];
    int num_points = 20; // The number of brave knights
    int k = 3;           // The number of noble houses (clusters)

    // Fetch the valiant coordinates of the points
    initialize_points(points, num_points);
    
    // Bestow upon the clusters the power of organization!
    kmeans_clustering(points, num_points, clusters, k);
    
    // Present the assembled clusters to the court
    print_clusters(clusters, k);
    
    return 0;
}

// A fateful encounter to initialize valiant points across the kingdom
void initialize_points(struct Point points[], int num_points) {
    srand(42); // Random seed for repeatability, like a wizard's spell

    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = rand() % 100; // X coordinate in the range 0 to 99
        points[i].coordinates[1] = rand() % 100; // Y coordinate in the range 0 to 99
    }
}

// The great K-Means clustering algorithm
void kmeans_clustering(struct Point points[], int num_points, struct Cluster clusters[], int k) {
    // Initialize clusters with random centroids from the points of the realm
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % num_points];
        clusters[i].member_count = 0; // Initially, no members in the cluster
    }

    int changed = 1; // A flag to check if clusters are changing
    while (changed) {
        changed = 0;

        // Clear the members of each cluster
        for (int i = 0; i < k; i++) {
            clusters[i].member_count = 0;
        }

        // Assign each point to the nearest cluster
        for (int i = 0; i < num_points; i++) {
            int nearest_cluster = find_nearest_cluster(points[i], clusters, k);
            clusters[nearest_cluster].members[clusters[nearest_cluster].member_count++] = points[i];

            if (nearest_cluster != i) {
                changed = 1; // A member has changed cluster
            }
        }

        // Re-calculate the centroids of each cluster
        calculate_centroids(clusters, k);
    }
}

// A method to calculate distances between two points
double distance(struct Point a, struct Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + pow(a.coordinates[1] - b.coordinates[1], 2));
}

// Discover the nearest cluster to the valiant point
int find_nearest_cluster(struct Point point, struct Cluster clusters[], int k) {
    int nearest = 0;
    double min_distance = distance(point, clusters[0].centroid);

    for (int i = 1; i < k; i++) {
        double dist = distance(point, clusters[i].centroid);
        if (dist < min_distance) {
            nearest = i;
            min_distance = dist;
        }
    }
    return nearest;
}

// Calculate the new centroids for each cluster
void calculate_centroids(struct Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0;
        double sum_y = 0;

        for (int j = 0; j < clusters[i].member_count; j++) {
            sum_x += clusters[i].members[j].coordinates[0];
            sum_y += clusters[i].members[j].coordinates[1];
        }

        if (clusters[i].member_count > 0) {
            clusters[i].centroid.coordinates[0] = sum_x / clusters[i].member_count;
            clusters[i].centroid.coordinates[1] = sum_y / clusters[i].member_count;
        }
    }
}

// A grand presentation of the gathered clusters and their members
void print_clusters(struct Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i);
        printf("  Centroid: (%.2f, %.2f)\n", clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);

        printf("  Members:\n");
        for (int j = 0; j < clusters[i].member_count; j++) {
            printf("    (%.2f, %.2f)\n", clusters[i].members[j].coordinates[0], clusters[i].members[j].coordinates[1]);
        }
        printf("\n");
    }
}