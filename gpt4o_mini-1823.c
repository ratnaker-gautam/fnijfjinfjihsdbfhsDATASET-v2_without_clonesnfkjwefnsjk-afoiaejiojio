//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define MAX_ITERATIONS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int count;
} Cluster;

double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void initialize_clusters(Cluster clusters[], int k, Point points[], int n) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % n];
        clusters[i].count = 0;
    }
}

void assign_points_to_clusters(Point points[], int n, Cluster clusters[], int k) {
    for (int i = 0; i < n; i++) {
        double min_distance = -1;
        int cluster_index = -1;

        for (int j = 0; j < k; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (min_distance == -1 || dist < min_distance) {
                min_distance = dist;
                cluster_index = j;
            }
        }

        clusters[cluster_index].count++;
    }
}

void update_centroids(Point points[], int n, Cluster clusters[], int k) {
    for (int j = 0; j < k; j++) {
        double sum_x = 0, sum_y = 0;
        for (int i = 0; i < n; i++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < 0.5) { // If the point belongs to the cluster
                sum_x += points[i].x;
                sum_y += points[i].y;
            }
        }
        clusters[j].centroid.x = sum_x / clusters[j].count;
        clusters[j].centroid.y = sum_y / clusters[j].count;
        clusters[j].count = 0; // Reset count for the next iteration
    }
}

void kmeans(Point points[], int n, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k, points, n);

    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        assign_points_to_clusters(points, n, clusters, k);
        update_centroids(points, n, clusters, k);
    }

    printf("Cluster centroids:\n");
    for (int i = 0; i < k; i++) {
        printf("Centroid %d: (%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
    }
}

int main() {
    srand(time(NULL));

    Point points[MAX_POINTS];
    int n, k;

    printf("Enter the number of points: ");
    scanf("%d", &n);
    printf("Enter the number of clusters (k): ");
    scanf("%d", &k);

    printf("Enter the points (x, y) coordinates:\n");
    for (int i = 0; i < n; i++) {
        printf("Point %d: ", i + 1);
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    kmeans(points, n, k);

    return 0;
}