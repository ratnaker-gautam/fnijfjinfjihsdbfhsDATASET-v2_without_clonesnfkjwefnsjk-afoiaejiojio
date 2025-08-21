//MISTRAL-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_CLUSTERS 3
#define MAX_DATA_POINTS 100

typedef struct {
    float x, y;
} Point;

typedef struct {
    Point centroid;
    int num_points;
} Cluster;

Cluster clusters[MAX_CLUSTERS];
Point data[MAX_DATA_POINTS];

void initialize_clusters() {
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i].num_points = 0;
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;
    }
}

int nearest_cluster(Point point) {
    float min_distance = INFINITY;
    int min_cluster = -1;

    for (int i = 0; i < MAX_CLUSTERS; i++) {
        float distance = sqrt(pow(point.x - clusters[i].centroid.x, 2) + pow(point.y - clusters[i].centroid.y, 2));
        if (distance < min_distance) {
            min_distance = distance;
            min_cluster = i;
        }
    }

    return min_cluster;
}

void update_clusters() {
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        int num_points_in_cluster = 0;
        float sum_x = 0, sum_y = 0;

        for (int j = 0; j < MAX_DATA_POINTS; j++) {
            int cluster_index = nearest_cluster(data[j]);
            if (clusters[cluster_index].num_points < MAX_DATA_POINTS / 2) {
                clusters[cluster_index].centroid.x += data[j].x;
                clusters[cluster_index].centroid.y += data[j].y;
                num_points_in_cluster++;
            }
        }

        if (num_points_in_cluster > 0) {
            clusters[i].centroid.x /= num_points_in_cluster;
            clusters[i].centroid.y /= num_points_in_cluster;
        }

        clusters[i].num_points = 0;
    }
}

int main() {
    initialize_clusters();

    for (int i = 0; i < 10; i++) {
        data[i].x = (float) (rand() / RAND_MAX * 100);
        data[i].y = (float) (rand() / RAND_MAX * 100);
    }

    for (int i = 0; i < 10; i++) {
        int cluster_index = nearest_cluster(data[i]);
        clusters[cluster_index].num_points++;
    }

    for (int i = 0; i < 5; i++) { // Run the algorithm 5 times
        update_clusters();
    }

    for (int i = 0; i < MAX_CLUSTERS; i++) {
        printf("Cluster %d: Centroid (%.2f, %.2f) with %d points\n", i, clusters[i].centroid.x, clusters[i].centroid.y, clusters[i].num_points);
    }

    return 0;
}