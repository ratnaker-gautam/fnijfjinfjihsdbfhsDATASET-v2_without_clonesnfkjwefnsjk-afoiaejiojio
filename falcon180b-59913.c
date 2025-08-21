//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLUSTERS 10
#define MAX_DATA_POINTS 100

typedef struct {
    int id;
    double x, y;
} DataPoint;

typedef struct {
    int num_data_points;
    DataPoint data_points[MAX_DATA_POINTS];
} Cluster;

void initialize_cluster(Cluster *cluster) {
    cluster->num_data_points = 0;
}

void add_data_point(Cluster *cluster, DataPoint data_point) {
    if (cluster->num_data_points >= MAX_DATA_POINTS) {
        printf("Error: Cluster is full.\n");
        return;
    }

    cluster->data_points[cluster->num_data_points++] = data_point;
}

void display_cluster(Cluster cluster) {
    printf("Cluster %d:\n", cluster.num_data_points);
    for (int i = 0; i < cluster.num_data_points; i++) {
        printf("(%d, %.2f, %.2f)\n", cluster.data_points[i].id, cluster.data_points[i].x, cluster.data_points[i].y);
    }
}

void k_means_clustering(DataPoint data_points[], int num_data_points, int num_clusters) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_cluster(clusters);

    srand(time(NULL));
    int cluster_ids[num_data_points];
    for (int i = 0; i < num_data_points; i++) {
        cluster_ids[i] = rand() % num_clusters;
    }

    for (int i = 0; i < num_data_points; i++) {
        add_data_point(&clusters[cluster_ids[i]], data_points[i]);
    }

    for (int i = 0; i < num_clusters; i++) {
        display_cluster(clusters[i]);
    }
}

int main() {
    DataPoint data_points[] = {{1, 1.0, 1.0}, {2, 2.0, 2.0}, {3, 3.0, 3.0}, {4, 4.0, 4.0}, {5, 5.0, 5.0}};
    int num_data_points = sizeof(data_points) / sizeof(data_points[0]);

    k_means_clustering(data_points, num_data_points, 2);

    return 0;
}