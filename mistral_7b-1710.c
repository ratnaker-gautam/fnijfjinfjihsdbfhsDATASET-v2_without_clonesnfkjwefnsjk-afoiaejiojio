//MISTRAL-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_CLUSTERS 3
#define NUM_DATA_POINTS 10
#define NUM_DIMENSIONS 2

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int num_points;
} Cluster;

Cluster clusters[MAX_CLUSTERS];
Point data_points[NUM_DATA_POINTS];

double euclidean_distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

int find_closest_cluster(Point point) {
    int min_distance_index = 0;
    double min_distance = INFINITY;

    for (int i = 0; i < MAX_CLUSTERS; i++) {
        Cluster* cluster = &clusters[i];
        double distance = euclidean_distance(point, cluster->centroid);

        if (distance < min_distance) {
            min_distance = distance;
            min_distance_index = i;
        }
    }

    return min_distance_index;
}

void initialize_clusters() {
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].num_points = 0;
        clusters[i].centroid.x = (double) rand() / RAND_MAX * 100;
        clusters[i].centroid.y = (double) rand() / RAND_MAX * 100;
    }
}

void assign_points_to_clusters() {
    for (int i = 0; i < NUM_DATA_POINTS; i++) {
        int cluster_index = find_closest_cluster(data_points[i]);
        clusters[cluster_index].num_points++;
    }
}

void update_centroids() {
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        Cluster* cluster = &clusters[i];
        double sum_x = 0, sum_y = 0;

        for (int j = 0; j < cluster->num_points; j++) {
            int index = j % NUM_DATA_POINTS;
            sum_x += data_points[index].x;
            sum_y += data_points[index].y;
        }

        cluster->centroid.x = sum_x / cluster->num_points;
        cluster->centroid.y = sum_y / cluster->num_points;
    }
}

int main() {
    initialize_clusters();

    for (int i = 0; i < NUM_DATA_POINTS; i++) {
        data_points[i].x = (double) rand() / RAND_MAX * 100;
        data_points[i].y = (double) rand() / RAND_MAX * 100;
    }

    assign_points_to_clusters();

    for (int iter = 0; iter < 10; iter++) {
        update_centroids();
        assign_points_to_clusters();
    }

    printf("Clusters:\n");
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        printf("Cluster %d: Centroid (%lf, %lf), %d points\n", i, clusters[i].centroid.x, clusters[i].centroid.y, clusters[i].num_points);
    }

    return 0;
}