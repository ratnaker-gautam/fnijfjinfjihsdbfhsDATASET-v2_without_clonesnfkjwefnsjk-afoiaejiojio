//Code Llama-13B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 10
#define MAX_DATA_POINTS 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int cluster_id;
    Point points[MAX_DATA_POINTS];
} Cluster;

void print_cluster(Cluster *cluster) {
    printf("Cluster %d: [", cluster->cluster_id);
    for (int i = 0; i < MAX_DATA_POINTS; i++) {
        printf("(%d, %d)", cluster->points[i].x, cluster->points[i].y);
        if (i != MAX_DATA_POINTS - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

void cluster_data(Point data[], int data_size, int num_clusters) {
    Cluster clusters[MAX_CLUSTERS];
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].cluster_id = i;
        for (int j = 0; j < MAX_DATA_POINTS; j++) {
            clusters[i].points[j].x = data[j].x;
            clusters[i].points[j].y = data[j].y;
        }
    }
    while (1) {
        for (int i = 0; i < num_clusters; i++) {
            for (int j = 0; j < data_size; j++) {
                double distance = sqrt(pow(clusters[i].points[0].x - data[j].x, 2) + pow(clusters[i].points[0].y - data[j].y, 2));
                for (int k = 1; k < MAX_DATA_POINTS; k++) {
                    double new_distance = sqrt(pow(clusters[i].points[k].x - data[j].x, 2) + pow(clusters[i].points[k].y - data[j].y, 2));
                    if (new_distance < distance) {
                        distance = new_distance;
                        clusters[i].points[0].x = data[j].x;
                        clusters[i].points[0].y = data[j].y;
                    }
                }
            }
        }
        for (int i = 0; i < num_clusters; i++) {
            print_cluster(&clusters[i]);
        }
        break;
    }
}

int main() {
    Point data[MAX_DATA_POINTS] = {
        {1, 1},
        {2, 2},
        {3, 3},
        {4, 4},
        {5, 5},
        {6, 6},
        {7, 7},
        {8, 8},
        {9, 9},
        {10, 10}
    };
    cluster_data(data, 10, 3);
    return 0;
}