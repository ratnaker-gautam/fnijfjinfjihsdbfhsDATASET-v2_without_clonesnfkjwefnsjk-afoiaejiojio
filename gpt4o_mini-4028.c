//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define MAX_ITERATIONS 100
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

// Function prototypes
void initialize_clusters(Cluster clusters[], int num_clusters);
int assign_points_to_clusters(Point points[], Cluster clusters[], int num_points, int num_clusters);
void update_centroids(Cluster clusters[], int num_clusters);
double calculate_distance(Point a, Point b);
void kmeans(Point points[], int num_points, int num_clusters);

int main() {
    Point points[MAX_POINTS];
    int num_points, num_clusters, i;

    // Input number of data points and clusters
    printf("Welcome to the K-Means Clustering Algorithm!\n");
    printf("Enter the number of data points (max %d): ", MAX_POINTS);
    scanf("%d", &num_points);
    if (num_points > MAX_POINTS) {
        printf("Too many points! Please keep it under %d.\n", MAX_POINTS);
        return 1;
    }

    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &num_clusters);
    if (num_clusters > MAX_CLUSTERS) {
        printf("Too many clusters! Please keep it under %d.\n", MAX_CLUSTERS);
        return 1;
    }

    // Input the points
    printf("Enter the coordinates of the points (x y):\n");
    for (i = 0; i < num_points; i++) {
        scanf("%lf %lf", &points[i].coordinates[0], &points[i].coordinates[1]);
    }

    // Run K-Means
    kmeans(points, num_points, num_clusters);

    return 0;
}

void kmeans(Point points[], int num_points, int num_clusters) {
    Cluster clusters[MAX_CLUSTERS];
    int changed;

    // Initialize clusters
    initialize_clusters(clusters, num_clusters);
    
    // Run K-Means Algorithm
    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        printf("Iteration %d:\n", iteration + 1);
        changed = assign_points_to_clusters(points, clusters, num_points, num_clusters);
        update_centroids(clusters, num_clusters);

        // Break if no point has changed clusters
        if (!changed) {
            printf("No changes in cluster assignments, stopping.\n");
            break;
        }
    }

    // Output the clusters
    printf("\nFinal clusters:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d (Centroid: (%.2f, %.2f)):\n", 
            i + 1, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("  Point %d: (%.2f, %.2f)\n",
                j + 1, clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
    }
}

void initialize_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = (Point){ .coordinates = { (rand() % 100) / 10.0, (rand() % 100) / 10.0 } };
        clusters[i].num_points = 0;
        printf("Initialized Cluster %d with centroid (%.2f, %.2f)\n", 
               i + 1, clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
    }
}

int assign_points_to_clusters(Point points[], Cluster clusters[], int num_points, int num_clusters) {
    int changed = 0;

    // Clear previous points in clusters
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].num_points = 0;
    }

    // Assign each point to the nearest cluster
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = 0;

        for (int j = 0; j < num_clusters; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }

        // Add point to the closest cluster
        clusters[closest_cluster].points[clusters[closest_cluster].num_points++] = points[i];
        changed = 1; // Change occurred
    }

    return changed;
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double sum_x = 0, sum_y = 0;

        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].coordinates[0];
            sum_y += clusters[i].points[j].coordinates[1];
        }

        if (clusters[i].num_points > 0) {
            clusters[i].centroid.coordinates[0] = sum_x / clusters[i].num_points;
            clusters[i].centroid.coordinates[1] = sum_y / clusters[i].num_points;
        }
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + 
                pow(a.coordinates[1] - b.coordinates[1], 2));
}