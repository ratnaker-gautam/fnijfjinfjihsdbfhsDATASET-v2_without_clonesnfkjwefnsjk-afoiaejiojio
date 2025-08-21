//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: complete
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#define MAX_CLUSTERS 10
#define MAX_POINTS 100
typedef struct {
    double x;
    double y;
} Point;
typedef struct {
    Point centroid;
    int num_points;
    Point *points;
} Cluster;
Cluster clusters[MAX_CLUSTERS];
int num_clusters;
Point points[MAX_POINTS];
int num_points;
double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}
void assign_points_to_clusters() {
    int i, j, min_cluster;
    double min_distance;
    for (i = 0; i < num_points; i++) {
        min_distance = INFINITY;
        for (j = 0; j < num_clusters; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < min_distance) {
                min_distance = dist;
                min_cluster = j;
            }
        }
        clusters[min_cluster].points[clusters[min_cluster].num_points] = points[i];
        clusters[min_cluster].num_points++;
    }
}
void update_centroids() {
    int i, j;
    for (i = 0; i < num_clusters; i++) {
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;
        for (j = 0; j < clusters[i].num_points; j++) {
            clusters[i].centroid.x += clusters[i].points[j].x;
            clusters[i].centroid.y += clusters[i].points[j].y;
        }
        if (clusters[i].num_points > 0) {
            clusters[i].centroid.x /= clusters[i].num_points;
            clusters[i].centroid.y /= clusters[i].num_points;
        }
    }
}
int main() {
    int i, j;
    num_clusters = 3;
    num_points = 100;
    for (i = 0; i < num_clusters; i++) {
        clusters[i].centroid.x = rand() % 100;
        clusters[i].centroid.y = rand() % 100;
        clusters[i].num_points = 0;
        clusters[i].points = malloc(MAX_POINTS * sizeof(Point));
    }
    for (i = 0; i < num_points; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }
    for (i = 0; i < 100; i++) {
        assign_points_to_clusters();
        update_centroids();
    }
    for (i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        for (j = 0; j < clusters[i].num_points; j++) {
            printf("(%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
    return 0;
}