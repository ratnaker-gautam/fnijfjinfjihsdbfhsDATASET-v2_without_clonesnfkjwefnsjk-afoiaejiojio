//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    float x;
    float y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

float euclidean_distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

void initialize_points(Point points[], int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        points[i].x = (float)(rand() % 100);
        points[i].y = (float)(rand() % 100);
    }
}

void initialize_clusters(Cluster clusters[], Point points[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[i];
        clusters[i].point_count = 0;
    }
}

int assign_points_to_clusters(Point points[], Cluster clusters[], int n, int k) {
    int cluster_assignment[MAX_POINTS];
    int changes = 0;

    for (int i = 0; i < n; i++) {
        float min_distance = INFINITY;
        int closest_cluster = -1;

        for (int j = 0; j < k; j++) {
            float distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }

        cluster_assignment[i] = closest_cluster;
        clusters[closest_cluster].points[clusters[closest_cluster].point_count++] = points[i];
        if (closest_cluster != cluster_assignment[i]) {
            changes++;
        }
    }
    return changes;
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        float x_sum = 0;
        float y_sum = 0;
        clusters[i].point_count = 0;
        
        for (int j = 0; j < MAX_POINTS; j++) {
            if (clusters[i].points[j].x != 0 || clusters[i].points[j].y != 0) {
                x_sum += clusters[i].points[j].x;
                y_sum += clusters[i].points[j].y;
                clusters[i].point_count++;
            }
        }

        if (clusters[i].point_count > 0) {
            clusters[i].centroid.x = x_sum / clusters[i].point_count;
            clusters[i].centroid.y = y_sum / clusters[i].point_count;
        }
    }
}

void k_means_clustering(Point points[], int n, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, points, k);
    
    int changes;
    do {
        changes = assign_points_to_clusters(points, clusters, n, k);
        update_centroids(clusters, k);
    } while (changes > 0);

    // Print final cluster assignments
    for (int i = 0; i < k; i++) {
        printf("Cluster %d Centroid: (%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points in cluster %d:\n", i + 1);
        for (int j = 0; j < MAX_POINTS && clusters[i].points[j].x != 0; j++) {
            printf("\t(%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}

int main() {
    Point points[MAX_POINTS];
    int n = 20; // Number of points
    int k = 3;  // Number of clusters

    initialize_points(points, n);
    k_means_clustering(points, n, k);
    
    return 0;
}