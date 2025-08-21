//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define MAX_ITERATIONS 100
#define DIMENSIONS 2

typedef struct {
    double x[DIMENSIONS];
    int cluster_id;
} Point;

typedef struct {
    double centroid[DIMENSIONS];
    int count;
} Cluster;

// Function prototypes
void initialize_points(Point points[], int num_points);
void initialize_clusters(Cluster clusters[], int k, Point points[], int num_points);
double distance(Point *p1, Cluster *c);
void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int k);
void update_clusters(Cluster clusters[], Point points[], int num_points, int k);
void k_means_clustering(Point points[], int num_points, Cluster clusters[], int k);

int main() {
    int num_points, k;

    // A tale begins with the setting forth
    printf("Enter the number of points (max %d): ", MAX_POINTS);
    scanf("%d", &num_points);
    if (num_points > MAX_POINTS || num_points <= 0) {
        printf("Alas! The number of points must be between 1 and %d.\n", MAX_POINTS);
        return 1;
    }

    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);
    if (k > MAX_CLUSTERS || k <= 0) {
        printf("The clusters must be between 1 and %d, dear friend.\n", MAX_CLUSTERS);
        return 1;
    }

    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    // Initialize the points
    initialize_points(points, num_points);
    // Initialize the clusters with points
    initialize_clusters(clusters, k, points, num_points);

    // Let the dance of the clustering commence!
    k_means_clustering(points, num_points, clusters, k);

    // Their outcome is revealed
    printf("\nClusters and their centroids:\n");
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid (%.2f, %.2f) with %d points\n", 
                i, clusters[i].centroid[0], clusters[i].centroid[1], clusters[i].count);
    }

    return 0;
}

void initialize_points(Point points[], int num_points) {
    printf("Make haste and enter the points:\n");
    for (int i = 0; i < num_points; i++) {
        printf("Point %d (x y): ", i + 1);
        scanf("%lf %lf", &points[i].x[0], &points[i].x[1]);
        points[i].cluster_id = -1; // Unassigned
    }
}

void initialize_clusters(Cluster clusters[], int k, Point points[], int num_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid[0] = points[i].x[0];
        clusters[i].centroid[1] = points[i].x[1];
        clusters[i].count = 0; // No points assigned yet
    }
}

double distance(Point *p1, Cluster *c) {
    return sqrt(pow(p1->x[0] - c->centroid[0], 2) + pow(p1->x[1] - c->centroid[1], 2));
}

void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int k) {
    for (int i = 0; i < num_points; i++) {
        double min_dist = INFINITY;
        int closest_cluster = -1;
        for (int j = 0; j < k; j++) {
            double dist = distance(&points[i], &clusters[j]);
            if (dist < min_dist) {
                min_dist = dist;
                closest_cluster = j;
            }
        }
        points[i].cluster_id = closest_cluster; // Assign point to the closest cluster
    }
}

void update_clusters(Cluster clusters[], Point points[], int num_points, int k) {
    // Reset clusters
    for (int i = 0; i < k; i++) {
        clusters[i].centroid[0] = 0;
        clusters[i].centroid[1] = 0;
        clusters[i].count = 0; // Reset count
    }

    // Update centroids
    for (int i = 0; i < num_points; i++) {
        int cluster_id = points[i].cluster_id;
        clusters[cluster_id].centroid[0] += points[i].x[0];
        clusters[cluster_id].centroid[1] += points[i].x[1];
        clusters[cluster_id].count++;
    }
    for (int i = 0; i < k; i++) {
        if (clusters[i].count > 0) {
            clusters[i].centroid[0] /= clusters[i].count;
            clusters[i].centroid[1] /= clusters[i].count;
        }
    }
}

void k_means_clustering(Point points[], int num_points, Cluster clusters[], int k) {
    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        assign_points_to_clusters(points, num_points, clusters, k);
        update_clusters(clusters, points, num_points, k);
    }
}