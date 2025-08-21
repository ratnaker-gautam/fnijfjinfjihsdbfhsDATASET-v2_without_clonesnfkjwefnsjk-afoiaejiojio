//Code Llama-13B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NAME_LENGTH 20
#define MAX_CLUSTERS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    float x;
    float y;
    float z;
} Point;

typedef struct {
    int id;
    Point points[MAX_CLUSTERS];
    int size;
} Cluster;

void print_points(Point *points, int size) {
    for (int i = 0; i < size; i++) {
        printf("Point %d: (%f, %f, %f)\n", i, points[i].x, points[i].y, points[i].z);
    }
}

void print_clusters(Cluster *clusters, int size) {
    for (int i = 0; i < size; i++) {
        printf("Cluster %d: ", clusters[i].id);
        print_points(clusters[i].points, clusters[i].size);
    }
}

float distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2) + pow(a.z - b.z, 2));
}

int assign_to_cluster(Point point, Cluster *clusters, int size) {
    float min_distance = INFINITY;
    int min_distance_cluster = -1;
    for (int i = 0; i < size; i++) {
        float d = distance(point, clusters[i].points[0]);
        if (d < min_distance) {
            min_distance = d;
            min_distance_cluster = i;
        }
    }
    return min_distance_cluster;
}

void cluster_points(Point *points, int size, Cluster *clusters, int cluster_size) {
    for (int i = 0; i < size; i++) {
        int cluster_id = assign_to_cluster(points[i], clusters, cluster_size);
        clusters[cluster_id].points[clusters[cluster_id].size] = points[i];
        clusters[cluster_id].size++;
    }
}

int main() {
    Point points[] = {
        { "Romeo", 1.0, 2.0, 3.0 },
        { "Juliet", 4.0, 5.0, 6.0 },
        { "Tybalt", 7.0, 8.0, 9.0 },
        { "Mercutio", 10.0, 11.0, 12.0 },
        { "Benvolio", 13.0, 14.0, 15.0 },
        { "Capulet", 16.0, 17.0, 18.0 },
        { "Montague", 19.0, 20.0, 21.0 },
        { "Lady Capulet", 22.0, 23.0, 24.0 },
        { "Lady Montague", 25.0, 26.0, 27.0 },
        { "Friar Lawrence", 28.0, 29.0, 30.0 },
        { "Paris", 31.0, 32.0, 33.0 },
        { "Juliet's Nurse", 34.0, 35.0, 36.0 }
    };

    int point_size = sizeof(points) / sizeof(points[0]);
    Cluster clusters[MAX_CLUSTERS];

    cluster_points(points, point_size, clusters, MAX_CLUSTERS);

    print_clusters(clusters, MAX_CLUSTERS);

    return 0;
}