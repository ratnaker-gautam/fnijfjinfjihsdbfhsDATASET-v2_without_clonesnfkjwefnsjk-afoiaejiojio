//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 10
#define MAX_POINTS 100

typedef struct {
    int id;
    double x, y;
} Point;

typedef struct {
    int num_points;
    Point *points;
} Cluster;

void initialize_clusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].num_points = 0;
        clusters[i].points = NULL;
    }
}

void add_point_to_cluster(Cluster *cluster, Point point) {
    Point *new_points = realloc(cluster->points, sizeof(Point) * (cluster->num_points + 1));
    if (new_points == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }
    cluster->points = new_points;
    cluster->points[cluster->num_points++] = point;
}

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void k_means_clustering(Point *points, int num_points, int num_clusters, Cluster *clusters) {
    initialize_clusters(clusters, num_clusters);
    for (int i = 0; i < num_points; i++) {
        int closest_cluster = 0;
        double min_distance = euclidean_distance(points[i], clusters[0].points[0]);
        for (int j = 1; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], clusters[j].points[0]);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        add_point_to_cluster(&clusters[closest_cluster], points[i]);
    }
}

void print_clusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%d, %lf, %lf)\n", clusters[i].points[j].id, clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}

int main() {
    Point points[] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}, {7, 7}, {8, 8}};
    int num_points = sizeof(points) / sizeof(points[0]);
    int num_clusters = 3;

    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, num_clusters);

    k_means_clustering(points, num_points, num_clusters, clusters);

    print_clusters(clusters, num_clusters);

    return 0;
}