//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLUSTERS 10
#define MAX_POINTS 100
#define DIMENSIONS 2
#define EPSILON 0.001
#define MAX_ITERATIONS 100

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point center;
    int count;
} Cluster;

Cluster clusters[MAX_CLUSTERS];

double euclidean_distance(Point a, Point b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

void init_clusters(int num_clusters, Point *points, int num_points) {
    srand(time(NULL));
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].center.x = (double)rand() / RAND_MAX;
        clusters[i].center.y = (double)rand() / RAND_MAX;
        clusters[i].count = 0;
    }
}

int assign_cluster(Cluster *clusters, int num_clusters, Point point) {
    int min_index = -1;
    double min_distance = euclidean_distance(clusters[0].center, point);

    for (int i = 1; i < num_clusters; i++) {
        double distance = euclidean_distance(clusters[i].center, point);
        if (distance < min_distance) {
            min_distance = distance;
            min_index = i;
        }
    }

    if (min_distance < EPSILON) {
        return -1;
    } else {
        clusters[min_index].count++;
        return min_index;
    }
}

void update_centers(Cluster *clusters, int num_clusters, Point *points, int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].count > 0) {
            clusters[i].center.x = 0;
            clusters[i].center.y = 0;
            for (int j = 0; j < num_points; j++) {
                if (assign_cluster(clusters, num_clusters, points[j]) == i) {
                    clusters[i].center.x += points[j].x;
                    clusters[i].center.y += points[j].y;
                }
            }
            clusters[i].center.x /= clusters[i].count;
            clusters[i].center.y /= clusters[i].count;
        }
    }
}

int main() {
    int num_clusters = 3;
    int num_points = 50;
    Point points[MAX_POINTS];

    for (int i = 0; i < num_points; i++) {
        points[i].x = (double)rand() / RAND_MAX;
        points[i].y = (double)rand() / RAND_MAX;
    }

    init_clusters(num_clusters, points, num_points);

    int num_iterations = 0;
    while (num_iterations < MAX_ITERATIONS) {
        num_iterations++;
        update_centers(clusters, num_clusters, points, num_points);
    }

    printf("Clustering complete!\n");

    return 0;
}