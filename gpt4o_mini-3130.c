//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: shocked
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

double calculate_distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void initialize_clusters(Cluster clusters[], int cluster_count, Point points[], int point_count) {
    for (int i = 0; i < cluster_count; i++) {
        clusters[i].centroid = points[i % point_count];
        clusters[i].point_count = 0;
    }
}

void assign_points_to_clusters(Cluster clusters[], int cluster_count, Point points[], int point_count) {
    for (int i = 0; i < point_count; i++) {
        double min_dist = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < cluster_count; j++) {
            double dist = calculate_distance(points[i], clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        double sum_x = 0;
        double sum_y = 0;

        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }

        if (clusters[i].point_count > 0) {
            clusters[i].centroid.x = sum_x / clusters[i].point_count;
            clusters[i].centroid.y = sum_y / clusters[i].point_count;
        }
    }
}

int has_centroids_changed(Cluster old_clusters[], Cluster new_clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        if (old_clusters[i].centroid.x != new_clusters[i].centroid.x ||
            old_clusters[i].centroid.y != new_clusters[i].centroid.y) {
            return 1; // Centroids have changed
        }
    }
    return 0; // Centroids haven't changed
}

void print_clusters(Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    int num_points, num_clusters;

    printf("Enter number of points: ");
    scanf("%d", &num_points);
    printf("Enter number of clusters: ");
    scanf("%d", &num_clusters);
    
    if (num_points > MAX_POINTS || num_clusters > MAX_CLUSTERS) {
        fprintf(stderr, "Error: Too many points or clusters.\n");
        return 1;
    }

    Point points[MAX_POINTS];
    printf("Enter the points (x y format):\n");
    for (int i = 0; i < num_points; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    Cluster old_clusters[MAX_CLUSTERS];
    Cluster new_clusters[MAX_CLUSTERS];

    initialize_clusters(new_clusters, num_clusters, points, num_points);

    int iterations = 0;
    do {
        // Copy new cluster state to old cluster state
        for (int i = 0; i < num_clusters; i++) {
            old_clusters[i] = new_clusters[i];
            new_clusters[i].point_count = 0; // Resetting for new assignment
        }

        assign_points_to_clusters(new_clusters, num_clusters, points, num_points);
        update_centroids(new_clusters, num_clusters);
        iterations++;

        printf("Iteration %d:\n", iterations);
        print_clusters(new_clusters, num_clusters);

    } while (has_centroids_changed(old_clusters, new_clusters, num_clusters));

    printf("Clustering completed after %d iterations.\n", iterations);
    return 0;
}