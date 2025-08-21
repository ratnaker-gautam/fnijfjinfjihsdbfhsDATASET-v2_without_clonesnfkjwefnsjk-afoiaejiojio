//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int point_count;
    Point points[MAX_POINTS];
} Cluster;

void calculate_centroids(Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        if (clusters[i].point_count > 0) {
            double sum_x = 0;
            double sum_y = 0;
            for (int j = 0; j < clusters[i].point_count; j++) {
                sum_x += clusters[i].points[j].x;
                sum_y += clusters[i].points[j].y;
            }
            clusters[i].centroid.x = sum_x / clusters[i].point_count;
            clusters[i].centroid.y = sum_y / clusters[i].point_count;
        }
    }
}

double calculate_distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void assign_points_to_clusters(Point points[], int point_count, Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        clusters[i].point_count = 0;
    }
    
    for (int i = 0; i < point_count; i++) {
        double min_distance = -1;
        int closest_cluster = -1;

        for (int j = 0; j < cluster_count; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (min_distance < 0 || distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        
        clusters[closest_cluster].points[clusters[closest_cluster].point_count++] = points[i];
    }
}

int clusters_changed(Cluster old_clusters[], Cluster new_clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        if (old_clusters[i].centroid.x != new_clusters[i].centroid.x ||
            old_clusters[i].centroid.y != new_clusters[i].centroid.y) {
            return 1;
        }
    }
    return 0;
}

void k_means(Point points[], int point_count, int cluster_count) {
    Cluster clusters[MAX_CLUSTERS];
    for (int i = 0; i < cluster_count; i++) {
        clusters[i].centroid = points[i];  // Initialize centroids to the first points
        clusters[i].point_count = 0;
    }

    Cluster old_clusters[MAX_CLUSTERS];

    do {
        for (int i = 0; i < cluster_count; i++) {
            old_clusters[i] = clusters[i];  // Backup current clusters
        }

        assign_points_to_clusters(points, point_count, clusters, cluster_count);
        calculate_centroids(clusters, cluster_count);
    } while (clusters_changed(old_clusters, clusters, cluster_count));

    // Output the results
    for (int i = 0; i < cluster_count; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    Point points[MAX_POINTS];
    int point_count;

    printf("Enter number of points (max %d): ", MAX_POINTS);
    scanf("%d", &point_count);

    if (point_count > MAX_POINTS) {
        fprintf(stderr, "Exceeded maximum number of points\n");
        return 1;
    }

    printf("Enter the points (x, y) format:\n");
    for (int i = 0; i < point_count; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    int cluster_count;
    printf("Enter number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &cluster_count);

    if (cluster_count > MAX_CLUSTERS) {
        fprintf(stderr, "Exceeded maximum number of clusters\n");
        return 1;
    }

    k_means(points, point_count, cluster_count);

    return 0;
}