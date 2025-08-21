//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 10
#define MAX_DATA_POINTS 100
#define EPSILON 0.0001

struct Point {
    double x;
    double y;
};

struct Cluster {
    int num_points;
    struct Point centroid;
};

void initialize_clusters(struct Cluster clusters[], int num_clusters, struct Point data_points[], int num_data_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].num_points = 0;
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;
    }
}

void add_point_to_cluster(struct Cluster clusters[], int num_clusters, struct Point data_points[], int num_data_points, int cluster_index, struct Point point) {
    clusters[cluster_index].num_points++;
    clusters[cluster_index].centroid.x += point.x;
    clusters[cluster_index].centroid.y += point.y;
}

void update_centroids(struct Cluster clusters[], int num_clusters, struct Point data_points[], int num_data_points) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].num_points > 0) {
            clusters[i].centroid.x /= clusters[i].num_points;
            clusters[i].centroid.y /= clusters[i].num_points;
        }
    }
}

int assign_points_to_clusters(struct Cluster clusters[], int num_clusters, struct Point data_points[], int num_data_points) {
    int assigned = 0;
    for (int i = 0; i < num_data_points; i++) {
        int best_cluster = -1;
        double best_distance = 100000;
        for (int j = 0; j < num_clusters; j++) {
            double distance = sqrt(pow(data_points[i].x - clusters[j].centroid.x, 2) + pow(data_points[i].y - clusters[j].centroid.y, 2));
            if (distance < best_distance) {
                best_distance = distance;
                best_cluster = j;
            }
        }
        if (best_distance < EPSILON) {
            assigned++;
        }
        add_point_to_cluster(clusters, num_clusters, data_points, num_data_points, best_cluster, data_points[i]);
    }
    return assigned;
}

void print_clusters(struct Cluster clusters[], int num_clusters, struct Point data_points[], int num_data_points) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: ", i);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%f, %f) ", data_points[clusters[i].num_points - 1 - j].x, data_points[clusters[i].num_points - 1 - j].y);
        }
        printf("\n");
    }
}

int main() {
    int num_clusters = 3;
    int num_data_points = 30;
    struct Point data_points[MAX_DATA_POINTS];
    struct Cluster clusters[MAX_CLUSTERS];

    initialize_clusters(clusters, num_clusters, data_points, num_data_points);

    for (int i = 0; i < num_data_points; i++) {
        data_points[i].x = rand() % 100;
        data_points[i].y = rand() % 100;
    }

    int num_assigned = assign_points_to_clusters(clusters, num_clusters, data_points, num_data_points);

    printf("Assigned %d out of %d data points\n", num_assigned, num_data_points);

    print_clusters(clusters, num_clusters, data_points, num_data_points);

    return 0;
}