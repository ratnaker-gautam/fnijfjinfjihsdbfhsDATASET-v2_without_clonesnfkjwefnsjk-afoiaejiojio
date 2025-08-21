//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: invasive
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
    Point center;
    Point *points;
    int point_count;
} Cluster;

// Function declarations
void initialize_points(Point points[], int count);
void initialize_clusters(Cluster clusters[], int k);
double euclidean_distance(Point p1, Point p2);
void assign_points_to_clusters(Point points[], Cluster clusters[], int n, int k);
void update_cluster_centers(Cluster clusters[], int k);
int has_converged(Cluster old_clusters[], Cluster new_clusters[], int k);
void k_means_clustering(Point points[], int n, int k);
void print_clusters(Cluster clusters[], int k);

int main() {
    Point points[MAX_POINTS];
    int n, k;

    printf("Enter the number of points (max %d): ", MAX_POINTS);
    scanf("%d", &n);

    if (n > MAX_POINTS) {
        printf("Exceeded maximum number of points.\n");
        return 1;
    }

    initialize_points(points, n);

    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);

    if (k > MAX_CLUSTERS) {
        printf("Exceeded maximum number of clusters.\n");
        return 1;
    }

    k_means_clustering(points, n, k);
    
    return 0;
}

void initialize_points(Point points[], int count) {
    for (int i = 0; i < count; i++) {
        points[i].x = (rand() % 100) / 10.0; // Random x coordinate
        points[i].y = (rand() % 100) / 10.0; // Random y coordinate
    }
}

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].center.x = (rand() % 100) / 10.0; // Random cluster center x
        clusters[i].center.y = (rand() % 100) / 10.0; // Random cluster center y
        clusters[i].points = malloc(MAX_POINTS * sizeof(Point));
        clusters[i].point_count = 0;
    }
}

double euclidean_distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

void assign_points_to_clusters(Point points[], Cluster clusters[], int n, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].point_count = 0; // Reset point count for each cluster
    }

    for (int i = 0; i < n; i++) {
        double min_distance = INT_MAX;
        int cluster_index = 0;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(points[i], clusters[j].center);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
    }
}

void update_cluster_centers(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].point_count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        if (clusters[i].point_count > 0) {
            clusters[i].center.x = sum_x / clusters[i].point_count;
            clusters[i].center.y = sum_y / clusters[i].point_count;
        }
    }
}

int has_converged(Cluster old_clusters[], Cluster new_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (old_clusters[i].center.x != new_clusters[i].center.x || 
            old_clusters[i].center.y != new_clusters[i].center.y) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void k_means_clustering(Point points[], int n, int k) {
    Cluster clusters[MAX_CLUSTERS];
    Cluster old_clusters[MAX_CLUSTERS];

    initialize_clusters(clusters, k);

    int iterations = 0;
    do {
        for (int i = 0; i < k; i++) {
            old_clusters[i] = clusters[i]; // Store old cluster centers
        }

        assign_points_to_clusters(points, clusters, n, k);
        update_cluster_centers(clusters, k);
        iterations++;

        printf("Iteration %d\n", iterations);
        print_clusters(clusters, k);

    } while (!has_converged(old_clusters, clusters, k) && iterations < 100);
    
    for (int i = 0; i < k; i++) {
        free(clusters[i].points);
    }
}

void print_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Center(%.2lf, %.2lf)\nPoints:\n", i + 1, clusters[i].center.x, clusters[i].center.y);
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (%.2lf, %.2lf)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}