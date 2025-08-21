//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = rand() % 100;  // Random x [0, 99]
        clusters[i].centroid.y = rand() % 100;  // Random y [0, 99]
        clusters[i].num_points = 0;
    }
}

void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int k) {
    for (int i = 0; i < num_points; i++) {
        double min_dist = INT_MAX;
        int cluster_index = 0;

        for (int j = 0; j < k; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].num_points++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].num_points == 0) continue;

        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }

        clusters[i].centroid.x = sum_x / clusters[i].num_points;
        clusters[i].centroid.y = sum_y / clusters[i].num_points;

        // Reset the num_points for next iteration
        clusters[i].num_points = 0;
    }
}

int clusters_changed(Cluster old_clusters[], Cluster new_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (old_clusters[i].centroid.x != new_clusters[i].centroid.x ||
            old_clusters[i].centroid.y != new_clusters[i].centroid.y)
            return 1; // Clusters have changed
    }
    return 0; // No change
}

int main() {
    srand(time(NULL));
    int num_points, k;

    printf("Enter the number of points: ");
    scanf("%d", &num_points);
    Point points[num_points];

    printf("Enter the points (x y):\n");
    for (int i = 0; i < num_points; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    printf("Enter the number of clusters: ");
    scanf("%d", &k);

    if (k > MAX_CLUSTERS || k <= 0) {
        printf("Number of clusters must be between 1 and %d\n", MAX_CLUSTERS);
        return 1;
    }

    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k);

    Cluster old_clusters[MAX_CLUSTERS];

    do {
        for (int i = 0; i < k; i++) {
            old_clusters[i] = clusters[i]; // Store old cluster centroids
        }

        assign_points_to_clusters(points, num_points, clusters, k);
        update_centroids(clusters, k);

    } while (clusters_changed(old_clusters, clusters, k));

    printf("\nFinal clusters:\n");
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid (%.2f, %.2f), Points:\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("    (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }

    return 0;
}