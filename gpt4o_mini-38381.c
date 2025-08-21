//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Linus Torvalds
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
    int count;
} Cluster;

void initialize_clusters(Cluster clusters[], int k, Point points[], int num_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[i % num_points];
        clusters[i].count = 0;
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void assign_points_to_clusters(Point points[], Cluster clusters[], int num_points, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].count = 0; // reset cluster count
    }
    
    for (int i = 0; i < num_points; i++) {
        double min_distance = calculate_distance(points[i], clusters[0].centroid);
        int closest_cluster = 0;
        
        for (int j = 1; j < k; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].count++;
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;
    }

    for (int i = 0; i < k; i++) {
        if (clusters[i].count > 0) {
            clusters[i].centroid.x /= clusters[i].count;
            clusters[i].centroid.y /= clusters[i].count;
        }
    }
}

int have_centroids_changed(Cluster old_clusters[], Cluster new_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (old_clusters[i].centroid.x != new_clusters[i].centroid.x ||
            old_clusters[i].centroid.y != new_clusters[i].centroid.y) {
            return 1;
        }
    }
    return 0;
}

void kmeans(Point points[], int num_points, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k, points, num_points);
    Cluster old_clusters[MAX_CLUSTERS];

    do {
        // Save old cluster configurations
        for (int i = 0; i < k; i++) {
            old_clusters[i] = clusters[i];
            clusters[i].count = 0; // reset count for the new iteration
        }

        assign_points_to_clusters(points, clusters, num_points, k);
        update_centroids(clusters, k);
        
    } while (have_centroids_changed(old_clusters, clusters, k));
}

void print_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid(%.2f, %.2f) Points Count: %d\n", 
            i, clusters[i].centroid.x, clusters[i].centroid.y, clusters[i].count);
    }
}

int main() {
    int num_points, k;
    Point points[MAX_POINTS];

    printf("Enter number of points: ");
    scanf("%d", &num_points);

    printf("Enter points (format: x y):\n");
    for (int i = 0; i < num_points; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    printf("Enter number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);
    if (k > MAX_CLUSTERS) {
        fprintf(stderr, "Number of clusters exceeds maximum allowed. Exiting.\n");
        return 1;
    }

    kmeans(points, num_points, k);

    return 0;
}