//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point center;
    Point points[MAX_DATA_POINTS];
    int point_count;
} Cluster;

// Function to calculate Euclidean distance between two points
double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Function to initialize clusters with random centers
void initialize_clusters(Cluster clusters[], int k, Point data[], int data_count) {
    for (int i = 0; i < k; i++) {
        clusters[i].center = data[rand() % data_count];
        clusters[i].point_count = 0;
    }
}

// Function to assign points to the nearest cluster
void assign_points_to_clusters(Cluster clusters[], int k, Point data[], int data_count) {
    for (int i = 0; i < k; i++) {
        clusters[i].point_count = 0; // Reset point count for each cluster
    }

    for (int i = 0; i < data_count; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < k; j++) {
            double distance = calculate_distance(data[i], clusters[j].center);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        clusters[cluster_index].points[clusters[cluster_index].point_count++] = data[i];
    }
}

// Function to update cluster centers
void update_cluster_centers(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].point_count == 0) continue; // Avoid division by zero
        
        double sum_x = 0.0, sum_y = 0.0;
        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        clusters[i].center.x = sum_x / clusters[i].point_count;
        clusters[i].center.y = sum_y / clusters[i].point_count;
    }
}

// Function to check if cluster centers have changed
int centers_changed(Cluster clusters[], Cluster previous_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].center.x != previous_clusters[i].center.x ||
            clusters[i].center.y != previous_clusters[i].center.y) {
            return 1;
        }
    }
    return 0;
}

// K-Means clustering algorithm
void kmeans_clustering(Point data[], int data_count, int k) {
    Cluster clusters[MAX_CLUSTERS], previous_clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k, data, data_count);

    do {
        for (int i = 0; i < k; i++) {
            previous_clusters[i] = clusters[i]; // Store previous centers
        }

        assign_points_to_clusters(clusters, k, data, data_count);
        update_cluster_centers(clusters, k);
        
    } while (centers_changed(clusters, previous_clusters, k));
    
    // Output final clusters
    for (int i = 0; i < k; i++) {
        printf("Cluster %d Center: (%.2f, %.2f)\n", i + 1, clusters[i].center.x, clusters[i].center.y);
        printf("Points in Cluster %d:\n", i + 1);
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}

int main() {
    // Sample data points
    Point data[MAX_DATA_POINTS] = {
        {1.0, 2.0}, {1.5, 1.8}, {5.0, 8.0}, {8.0, 8.0},
        {1.0, 0.6}, {9.0, 11.0}, {8.0, 2.0}, {10.0, 2.0},
        {9.0, 3.0}, {5.0, 2.0}, {6.0, 6.0}, {2.0, 3.0}
    };
    int data_count = 12;
    int k = 3; // Number of clusters

    printf("Running K-Means Clustering with %d clusters...\n", k);
    kmeans_clustering(data, data_count, k);

    return 0;
}