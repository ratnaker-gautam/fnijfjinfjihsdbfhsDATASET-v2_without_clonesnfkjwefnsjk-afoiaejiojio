//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Ada Lovelace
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
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void initialize_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[i % num_points];
        clusters[i].point_count = 0;
    }
}

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    int changes = 0;
    for (int i = 0; i < num_points; i++) {
        int closest_cluster = 0;
        double min_distance = euclidean_distance(points[i], clusters[0].centroid);

        for (int j = 1; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }

        if (clusters[closest_cluster].point_count < MAX_POINTS) {
            clusters[closest_cluster].points[clusters[closest_cluster].point_count++] = points[i];
        }
        if (closest_cluster != i) {
            changes++;
        }
    }
    return changes;
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double sum_x = 0, sum_y = 0;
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

void print_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d Centroid: (%.2f, %.2f)\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("    (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

int main() {
    Point points[MAX_POINTS] = {
        {1.0, 2.0}, {1.5, 1.8}, {5.0, 8.0}, {8.0, 8.0},
        {1.0, 0.6}, {9.0, 11.0}, {8.0, 2.0}, {10.0, 2.0},
        {9.0, 3.0}
    };

    int num_points = 9;
    int num_clusters = 3;
    Cluster clusters[MAX_CLUSTERS];

    initialize_clusters(clusters, num_clusters, points, num_points);
    
    int changes;
    do {
        for (int i = 0; i < num_clusters; i++) {
            clusters[i].point_count = 0;  // Reset the point count for each cluster
        }

        changes = assign_points_to_clusters(points, num_points, clusters, num_clusters);
        update_centroids(clusters, num_clusters);
        
    } while (changes > 0);

    print_clusters(clusters, num_clusters);
    
    return 0;
}