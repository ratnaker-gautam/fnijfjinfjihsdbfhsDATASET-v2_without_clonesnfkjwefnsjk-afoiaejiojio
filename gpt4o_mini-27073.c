//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 1000
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int count;
} Cluster;

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void assignClusters(Point *points, Cluster *clusters, int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_dist = distance(points[i], clusters[0].centroid);
        int cluster_index = 0;

        for (int j = 1; j < num_clusters; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                cluster_index = j;
            }
        }
        clusters[cluster_index].count++;
    }
}

void updateCentroids(Point *points, Cluster *clusters, int num_points, int num_clusters) {
    for (int j = 0; j < num_clusters; j++) {
        clusters[j].centroid.x = 0;
        clusters[j].centroid.y = 0;
        clusters[j].count = 0;
    }

    for (int i = 0; i < num_points; i++) {
        double min_dist = distance(points[i], clusters[0].centroid);
        int cluster_index = 0;

        for (int j = 1; j < num_clusters; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                cluster_index = j;
            }
        }
        clusters[cluster_index].centroid.x += points[i].x;
        clusters[cluster_index].centroid.y += points[i].y;
        clusters[cluster_index].count++;
    }

    for (int j = 0; j < num_clusters; j++) {
        if (clusters[j].count != 0) {
            clusters[j].centroid.x /= clusters[j].count;
            clusters[j].centroid.y /= clusters[j].count;
        }
    }
}

void kMeans(Point *points, int num_points, Cluster *clusters, int num_clusters) {
    int iterations = 100; 
    for (int i = 0; i < iterations; i++) {
        assignClusters(points, clusters, num_points, num_clusters);
        updateCentroids(points, clusters, num_points, num_clusters);
    }
}

void printClusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Centroid (%.2f, %.2f), Points Count: %d\n", 
                i + 1, clusters[i].centroid.x, clusters[i].centroid.y, clusters[i].count);
    }
}

int main() {
    int num_points, num_clusters;
    printf("Enter number of points (max %d): ", MAX_POINTS);
    scanf("%d", &num_points);
    if (num_points > MAX_POINTS || num_points <= 0) {
        printf("Number of points should be between 1 and %d.\n", MAX_POINTS);
        return -1;
    }

    printf("Enter number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &num_clusters);
    if (num_clusters > MAX_CLUSTERS || num_clusters <= 0) {
        printf("Number of clusters should be between 1 and %d.\n", MAX_CLUSTERS);
        return -1;
    }

    Point *points = malloc(num_points * sizeof(Point));
    Cluster *clusters = malloc(num_clusters * sizeof(Cluster));
    
    srand(time(NULL));
    for (int i = 0; i < num_points; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    for (int j = 0; j < num_clusters; j++) {
        clusters[j].centroid.x = rand() % 100;
        clusters[j].centroid.y = rand() % 100;
        clusters[j].count = 0;
    }

    kMeans(points, num_points, clusters, num_clusters);
    printClusters(clusters, num_clusters);

    free(points);
    free(clusters);

    return 0;
}