//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITEMS 1000
#define MAX_CLUSTERS 100

typedef struct {
    int size;
    double *items;
    double *centroids;
} Cluster;

void initCluster(Cluster *cluster) {
    cluster->size = 0;
    cluster->items = (double *)malloc(sizeof(double) * MAX_ITEMS);
    cluster->centroids = (double *)malloc(sizeof(double) * MAX_CLUSTERS);
    for (int i = 0; i < MAX_CLUSTERS; i++)
        cluster->centroids[i] = 0.0;
}

void freeCluster(Cluster *cluster) {
    free(cluster->items);
    free(cluster->centroids);
}

void kmeans(Cluster *clusters, int numClusters, int numItems, double *items) {
    for (int i = 0; i < numClusters; i++) {
        clusters[i].size = 0;
        clusters[i].centroids[i] = 0.0;
    }

    for (int i = 0; i < numItems; i++) {
        int clusterIdx = -1;
        double minDist = 1000.0;

        for (int j = 0; j < numClusters; j++) {
            double dist = sqrt(pow((clusters[j].centroids[i] - items[i]), 2));
            if (dist < minDist) {
                clusterIdx = j;
                minDist = dist;
            }
        }

        clusters[clusterIdx].size++;
        clusters[clusterIdx].centroids[i] = items[i];
    }
}

int main() {
    double items[MAX_ITEMS];
    int numItems = 1000;
    int numClusters = 10;

    for (int i = 0; i < numItems; i++) {
        double r = (double)rand() / RAND_MAX;
        double theta = (double)rand() / RAND_MAX;
        items[i] = (double)i + (r * 2 * M_PI * theta);
    }

    Cluster clusters[numClusters];
    for (int i = 0; i < numClusters; i++) {
        initCluster(&clusters[i]);
    }

    kmeans(clusters, numClusters, numItems, items);

    printf("Clusters:\n");
    for (int i = 0; i < numClusters; i++) {
        printf("Cluster %d: ", i);
        for (int j = 0; j < clusters[i].size; j++)
            printf("%.2f ", clusters[i].centroids[j]);
        printf("\n");
    }

    printf("Number of items in each cluster:\n");
    for (int i = 0; i < numClusters; i++)
        printf("%d ", clusters[i].size);

    printf("\n");

    return 0;
}