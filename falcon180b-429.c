//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000
#define MAX_CLUSTERS 10
#define EPSILON 0.001

typedef struct {
    int id;
    double x, y;
} Point;

typedef struct {
    int num_points;
    Point *points;
} Cluster;

void init_cluster(Cluster *cluster) {
    cluster->num_points = 0;
    cluster->points = (Point *)malloc(MAX_POINTS * sizeof(Point));
}

void destroy_cluster(Cluster *cluster) {
    free(cluster->points);
}

void add_point(Cluster *cluster, int id, double x, double y) {
    if (cluster->num_points >= MAX_POINTS) {
        printf("Error: Cluster is full.\n");
        return;
    }

    Point *point = &cluster->points[cluster->num_points];
    point->id = id;
    point->x = x;
    point->y = y;
    cluster->num_points++;
}

void k_means(Point *points, int num_points, int num_clusters, Cluster *clusters) {
    int i, j;
    double min_distance = INFINITY;
    int min_index = -1;

    for (i = 0; i < num_points; i++) {
        min_distance = INFINITY;
        min_index = -1;

        for (j = 0; j < num_clusters; j++) {
            double distance = sqrt(pow(points[i].x - clusters[j].points[0].x, 2) + pow(points[i].y - clusters[j].points[0].y, 2));

            if (distance < min_distance || min_index == -1) {
                min_distance = distance;
                min_index = j;
            }
        }

        add_point(clusters + min_index, points[i].id, points[i].x, points[i].y);
    }
}

void print_cluster(Cluster *cluster) {
    printf("Cluster %d:\n", cluster->num_points);
    for (int i = 0; i < cluster->num_points; i++) {
        printf("(%d, %lf, %lf)\n", cluster->points[i].id, cluster->points[i].x, cluster->points[i].y);
    }
}

int main() {
    Point points[] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}, {7, 7}, {8, 8}, {9, 9}};
    int num_points = sizeof(points) / sizeof(Point);
    int num_clusters = 3;

    Cluster clusters[MAX_CLUSTERS];

    for (int i = 0; i < num_clusters; i++) {
        init_cluster(clusters + i);
    }

    srand(time(NULL));
    for (int i = 0; i < num_points; i++) {
        int cluster_index = rand() % num_clusters;
        add_point(clusters + cluster_index, i + 1, points[i].x, points[i].y);
    }

    k_means(points, num_points, num_clusters, clusters);

    for (int i = 0; i < num_clusters; i++) {
        print_cluster(clusters + i);
    }

    return 0;
}