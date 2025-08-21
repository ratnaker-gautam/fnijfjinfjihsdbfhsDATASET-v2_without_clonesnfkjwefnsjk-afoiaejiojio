//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int count;
} Cluster;

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initialize_clusters(Cluster clusters[], int k, Point points[], int num_points) {
    for (int i = 0; i < k; ++i) {
        clusters[i].centroid = points[i % num_points]; // Simple initialization
        clusters[i].count = 0;
    }
}

void assign_clusters(Point points[], int num_points, Cluster clusters[], int k) {
    for (int i = 0; i < num_points; ++i) {
        double min_dist = distance(points[i], clusters[0].centroid);
        int cluster_index = 0;

        for (int j = 1; j < k; ++j) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                cluster_index = j;
            }
        }
        clusters[cluster_index].points[clusters[cluster_index].count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; ++i) {
        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].count; ++j) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        clusters[i].centroid.x = sum_x / clusters[i].count;
        clusters[i].centroid.y = sum_y / clusters[i].count;
    }
}

void print_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; ++i) {
        printf("Cluster %d:\n", i + 1);
        for (int j = 0; j < clusters[i].count; ++j) {
            printf("Point(%f, %f) ", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\nCentroid(%f, %f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
    }
}

int main() {
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int num_points, k;

    printf("Enter number of points (max %d): ", MAX_POINTS);
    scanf("%d", &num_points);

    for (int i = 0; i < num_points; ++i) {
        printf("Enter coordinates for point %d (x y): ", i + 1);
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    printf("Enter number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);

    if (k > MAX_CLUSTERS || k > num_points) {
        printf("Invalid number of clusters!\n");
        return 1;
    }

    initialize_clusters(clusters, k, points, num_points);

    int iterations = 0;
    const int max_iterations = 10;
    while (iterations < max_iterations) {
        for (int i = 0; i < k; ++i) {
            clusters[i].count = 0; // Resetting points in clusters
        }

        assign_clusters(points, num_points, clusters, k);
        update_centroids(clusters, k);
        iterations++;
    }

    print_clusters(clusters, k);
    return 0;
}