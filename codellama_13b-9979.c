//Code Llama-13B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: introspective
/*
 * Unique C Clustering Algorithm Implementation
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_CLUSTERS 5
#define MAX_DISTANCE 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point point;
    int cluster;
} PointCluster;

void print_point(Point point) {
    printf("(%d, %d)\n", point.x, point.y);
}

void print_cluster(PointCluster cluster) {
    printf("Cluster %d: ", cluster.cluster);
    print_point(cluster.point);
}

void print_clusters(PointCluster clusters[], int n) {
    for (int i = 0; i < n; i++) {
        print_cluster(clusters[i]);
    }
}

int manhattan_distance(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int euclidean_distance(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

int min_distance(PointCluster clusters[], int n, Point p) {
    int min_dist = MAX_DISTANCE;
    int cluster = 0;
    for (int i = 0; i < n; i++) {
        int dist = manhattan_distance(p, clusters[i].point);
        if (dist < min_dist) {
            min_dist = dist;
            cluster = i;
        }
    }
    return cluster;
}

void kmeans_clustering(PointCluster clusters[], int n, Point points[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].point = points[i];
        clusters[i].cluster = i;
    }
    while (1) {
        int n_clusters = 0;
        for (int i = 0; i < n; i++) {
            Point p = points[i];
            int cluster = min_distance(clusters, k, p);
            clusters[cluster].point = p;
            clusters[cluster].cluster = cluster;
            n_clusters++;
        }
        if (n_clusters == k) {
            break;
        }
    }
}

int main() {
    Point points[] = {
        {0, 0},
        {1, 1},
        {2, 2},
        {3, 3},
        {4, 4},
        {5, 5},
        {6, 6},
        {7, 7},
        {8, 8},
        {9, 9},
        {10, 10},
        {11, 11},
        {12, 12},
        {13, 13},
        {14, 14},
        {15, 15},
        {16, 16},
        {17, 17},
        {18, 18},
        {19, 19},
    };
    PointCluster clusters[NUM_CLUSTERS];
    kmeans_clustering(clusters, NUM_CLUSTERS, points, NUM_CLUSTERS);
    print_clusters(clusters, NUM_CLUSTERS);
    return 0;
}