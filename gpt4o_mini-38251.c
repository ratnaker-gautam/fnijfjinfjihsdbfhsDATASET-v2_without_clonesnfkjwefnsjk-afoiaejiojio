//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define MAX_ITERATIONS 100

typedef struct Point {
    float x;
    float y;
    int cluster_id;
} Point;

typedef struct Cluster {
    float x;
    float y;
    int point_count;
} Cluster;

void generate_random_points(Point points[], int count) {
    for (int i = 0; i < count; i++) {
        points[i].x = (float)(rand() % 100);
        points[i].y = (float)(rand() % 100);
        points[i].cluster_id = -1;
    }
}

void initialize_clusters(Cluster clusters[], Point points[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].x = points[rand() % MAX_POINTS].x;
        clusters[i].y = points[rand() % MAX_POINTS].y;
        clusters[i].point_count = 0;
    }
}

float euclidean_distance(Point p, Cluster c) {
    return sqrt(pow(p.x - c.x, 2) + pow(p.y - c.y, 2));
}

void assign_points_to_clusters(Point points[], Cluster clusters[], int n, int k) {
    for (int i = 0; i < n; i++) {
        float min_dist = INFINITY;
        int closest_cluster = -1;
        for (int j = 0; j < k; j++) {
            float dist = euclidean_distance(points[i], clusters[j]);
            if (dist < min_dist) {
                min_dist = dist;
                closest_cluster = j;
            }
        }
        points[i].cluster_id = closest_cluster;
        clusters[closest_cluster].point_count++;
    }
}

void update_clusters(Cluster clusters[], Point points[], int n, int k) {
    for (int j = 0; j < k; j++) {
        clusters[j].x = 0.0;
        clusters[j].y = 0.0;
        clusters[j].point_count = 0;
    }

    for (int i = 0; i < n; i++) {
        int cluster_id = points[i].cluster_id;
        clusters[cluster_id].x += points[i].x;
        clusters[cluster_id].y += points[i].y;
        clusters[cluster_id].point_count++;
    }

    for (int j = 0; j < k; j++) {
        if (clusters[j].point_count > 0) {
            clusters[j].x /= clusters[j].point_count;
            clusters[j].y /= clusters[j].point_count;
        }
    }
}

int main() {
    srand(time(NULL));

    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int k = 3; // Number of clusters
    int iterations = 0;

    generate_random_points(points, MAX_POINTS);
    initialize_clusters(clusters, points, k);

    while (iterations < MAX_ITERATIONS) {
        assign_points_to_clusters(points, clusters, MAX_POINTS, k);
        update_clusters(clusters, points, MAX_POINTS, k);
        iterations++;
    }

    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid at (%.2f, %.2f)\n", i, clusters[i].x, clusters[i].y);
    }

    for (int i = 0; i < MAX_POINTS; i++) {
        printf("Point (%.2f, %.2f) is in Cluster %d\n", points[i].x, points[i].y, points[i].cluster_id);
    }

    return 0;
}