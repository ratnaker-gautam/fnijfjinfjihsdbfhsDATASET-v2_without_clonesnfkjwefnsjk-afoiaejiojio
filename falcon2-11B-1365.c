//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_NUM_OF_CLUSTERS 5
#define MAX_NUM_OF_ITEMS 1000

typedef struct {
    int item_id;
    double distance;
} Item;

typedef struct {
    int cluster_id;
    double center[2];
} Cluster;

void print_clusters(Cluster clusters[MAX_NUM_OF_CLUSTERS]) {
    printf("Cluster 1:\t%f %f\n", clusters[0].center[0], clusters[0].center[1]);
    printf("Cluster 2:\t%f %f\n", clusters[1].center[0], clusters[1].center[1]);
    printf("Cluster 3:\t%f %f\n", clusters[2].center[0], clusters[2].center[1]);
    printf("Cluster 4:\t%f %f\n", clusters[3].center[0], clusters[3].center[1]);
    printf("Cluster 5:\t%f %f\n", clusters[4].center[0], clusters[4].center[1]);
}

double calculate_distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
}

void initialize_clusters(Cluster clusters[MAX_NUM_OF_CLUSTERS]) {
    for (int i = 0; i < MAX_NUM_OF_CLUSTERS; i++) {
        clusters[i].cluster_id = i;
        clusters[i].center[0] = 0.0;
        clusters[i].center[1] = 0.0;
    }
}

void update_clusters(Cluster clusters[MAX_NUM_OF_CLUSTERS], Item items[MAX_NUM_OF_ITEMS], int num_of_items) {
    for (int i = 0; i < num_of_items; i++) {
        int closest_cluster_id = -1;
        double min_distance = 1000.0;
        for (int j = 0; j < MAX_NUM_OF_CLUSTERS; j++) {
            double distance = calculate_distance(items[i].item_id, 0.0, clusters[j].center[0], clusters[j].center[1]);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster_id = j;
            }
        }
        if (closest_cluster_id!= -1) {
            clusters[closest_cluster_id].center[0] += items[i].item_id;
            clusters[closest_cluster_id].center[1] += items[i].distance;
        }
    }
}

void main() {
    Cluster clusters[MAX_NUM_OF_CLUSTERS];
    initialize_clusters(clusters);
    Item items[MAX_NUM_OF_ITEMS];
    int num_of_items = 100;
    for (int i = 0; i < num_of_items; i++) {
        items[i].item_id = i + 1;
        items[i].distance = i * 10.0;
    }
    update_clusters(clusters, items, num_of_items);
    print_clusters(clusters);
}