//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 100
#define MAX_POINTS 1000

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point center;
    int num_points;
    Point *points;
} Cluster;

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void assign_points_to_clusters(Cluster *clusters, Point *points, int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int min_cluster_index = -1;
        for (int j = 0; j < num_clusters; j++) {
            double distance_to_cluster = distance(points[i], clusters[j].center);
            if (distance_to_cluster < min_distance) {
                min_distance = distance_to_cluster;
                min_cluster_index = j;
            }
        }
        clusters[min_cluster_index].points[clusters[min_cluster_index].num_points] = points[i];
        clusters[min_cluster_index].num_points++;
    }
}

void update_cluster_centers(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double x = 0;
        double y = 0;
        for (int j = 0; j < clusters[i].num_points; j++) {
            x += clusters[i].points[j].x;
            y += clusters[i].points[j].y;
        }
        clusters[i].center.x = x / clusters[i].num_points;
        clusters[i].center.y = y / clusters[i].num_points;
    }
}

int main() {
    int num_points, num_clusters;
    printf("Enter the number of points: ");
    scanf("%d", &num_points);
    printf("Enter the number of clusters: ");
    scanf("%d", &num_clusters);

    Point *points = malloc(num_points * sizeof(Point));
    for (int i = 0; i < num_points; i++) {
        printf("Enter the x-coordinate of point %d: ", i + 1);
        scanf("%lf", &points[i].x);
        printf("Enter the y-coordinate of point %d: ", i + 1);
        scanf("%lf", &points[i].y);
    }

    Cluster *clusters = malloc(num_clusters * sizeof(Cluster));
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].center.x = 0;
        clusters[i].center.y = 0;
        clusters[i].num_points = 0;
        clusters[i].points = malloc(num_points * sizeof(Point));
    }

    assign_points_to_clusters(clusters, points, num_points, num_clusters);
    update_cluster_centers(clusters, num_clusters);

    printf("The clusters are:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i + 1);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%lf, %lf)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }

    return 0;
}