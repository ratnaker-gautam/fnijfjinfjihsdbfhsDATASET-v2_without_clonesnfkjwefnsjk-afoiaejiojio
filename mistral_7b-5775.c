//MISTRAL-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define N 100
#define K 3

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    int label;
    double centroid[2];
    double sum_x, sum_y, count;
} Cluster;

Cluster clusters[K];

void initialize_clusters(Cluster clusters[]) {
    int i;
    for (i = 0; i < K; i++) {
        clusters[i].label = i;
        clusters[i].count = 0;
        clusters[i].sum_x = 0;
        clusters[i].sum_y = 0;
    }
}

int closest_cluster(Point p, Cluster clusters[]) {
    int i, min_dist_index;
    double min_dist = INFINITY;

    for (i = 0; i < K; i++) {
        double dist = sqrt(pow(p.x - clusters[i].centroid[0], 2) + pow(p.y - clusters[i].centroid[1], 2));
        if (dist < min_dist) {
            min_dist = dist;
            min_dist_index = i;
        }
    }

    return min_dist_index;
}

void update_clusters(Point p, Cluster clusters[]) {
    int label = closest_cluster(p, clusters);

    clusters[label].count++;
    clusters[label].sum_x += p.x;
    clusters[label].sum_y += p.y;
}

void compute_centroids(Cluster clusters[]) {
    int i;
    for (i = 0; i < K; i++) {
        if (clusters[i].count > 0) {
            clusters[i].centroid[0] = clusters[i].sum_x / clusters[i].count;
            clusters[i].centroid[1] = clusters[i].sum_y / clusters[i].count;
        }
    }
}

int main() {
    Point data[N];
    int i;

    for (i = 0; i < N; i++) {
        data[i].x = (double) rand() / RAND_MAX * 10;
        data[i].y = (double) rand() / RAND_MAX * 10;
    }

    initialize_clusters(clusters);

    for (i = 0; i < 10; i++) {
        int label = closest_cluster(data[i], clusters);
        update_clusters(data[i], clusters);
    }

    compute_centroids(clusters);

    for (i = 0; i < K; i++) {
        printf("Cluster %d: (%lf, %lf)\n", clusters[i].label, clusters[i].centroid[0], clusters[i].centroid[1]);
    }

    return 0;
}