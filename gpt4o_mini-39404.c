//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define K 3           // number of clusters

typedef struct {
    float x, y;
} Point;

typedef struct {
    Point center;
    Point points[MAX_POINTS];
    int count;
} Cluster;

float euclidean_distance(Point a, Point b) {
    float distance = sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
    return distance;
}

void initialize_clusters(Cluster clusters[]) {
    for (int i = 0; i < K; i++) {
        clusters[i].center.x = rand() % 100;
        clusters[i].center.y = rand() % 100;
        clusters[i].count = 0;
    }
}

void assign_points_to_clusters(Point points[], int n, Cluster clusters[]) {
    for (int i = 0; i < n; i++) {
        float min_distance = __FLT_MAX__;
        int cluster_index = -1;
        
        for (int j = 0; j < K; j++) {
            float distance = euclidean_distance(points[i], clusters[j].center);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].count] = points[i];
        clusters[cluster_index].count++;
    }
}

void update_cluster_centers(Cluster clusters[]) {
    for (int i = 0; i < K; i++) {
        float sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        
        clusters[i].center.x = sum_x / clusters[i].count;
        clusters[i].center.y = sum_y / clusters[i].count;
        clusters[i].count = 0; // Reset for next iteration
    }
}

void k_means_clustering(Point points[], int n) {
    Cluster clusters[K];
    initialize_clusters(clusters);
    
    for (int i = 0; i < 100; i++) {
        assign_points_to_clusters(points, n, clusters);
        update_cluster_centers(clusters);
    }

    // Print the final clusters
    printf("\nClusters of Love:\n");
    for (int i = 0; i < K; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Center: (%.2f, %.2f)\n", clusters[i].center.x, clusters[i].center.y);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Point points[MAX_POINTS];
    int n = 15; // Number of points that represent the lovers' journey

    // Generating random points in the beautiful realm of love
    for (int i = 0; i < n; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    // Begin the clustering of memories
    printf("Lovers' Journey Points:\n");
    for (int i = 0; i < n; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, points[i].x, points[i].y);
    }

    // K-means clustering to find their paths of love
    k_means_clustering(points, n);

    return 0;
}