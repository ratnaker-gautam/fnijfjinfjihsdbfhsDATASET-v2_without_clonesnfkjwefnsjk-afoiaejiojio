//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double points[MAX_DATA_POINTS][DIMENSIONS];
    int num_points;
} Dataset;

typedef struct {
    double centroid[DIMENSIONS];
    int cluster_size;
} Cluster;

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid[0] = rand() % 100; // Random x-coordinate
        clusters[i].centroid[1] = rand() % 100; // Random y-coordinate
        clusters[i].cluster_size = 0;
    }
}

double euclidean_distance(double point[], double centroid[]) {
    return sqrt(pow(point[0] - centroid[0], 2) + pow(point[1] - centroid[1], 2));
}

int assign_clusters(Dataset *dataset, Cluster clusters[], int k) {
    int assignments[MAX_DATA_POINTS];
    int changed = 0;

    for (int i = 0; i < dataset->num_points; i++) {
        double min_distance = INFINITY;
        int closest = -1;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(dataset->points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest = j;
            }
        }

        if (assignments[i] != closest) {
            assignments[i] = closest;
            changed++;
        }
    }

    return changed;
}

void update_centroids(Dataset *dataset, Cluster clusters[], int assignments[], int k) {
    for (int j = 0; j < k; j++) {
        clusters[j].centroid[0] = 0;
        clusters[j].centroid[1] = 0;
        clusters[j].cluster_size = 0;
    }

    for (int i = 0; i < dataset->num_points; i++) {
        clusters[assignments[i]].centroid[0] += dataset->points[i][0];
        clusters[assignments[i]].centroid[1] += dataset->points[i][1];
        clusters[assignments[i]].cluster_size++;
    }

    for (int j = 0; j < k; j++) {
        if (clusters[j].cluster_size > 0) {
            clusters[j].centroid[0] /= clusters[j].cluster_size;
            clusters[j].centroid[1] /= clusters[j].cluster_size;
        }
    }
}

void k_means_clustering(Dataset *dataset, Cluster clusters[], int k) {
    int assignments[MAX_DATA_POINTS];
    int changed;

    do {
        changed = assign_clusters(dataset, clusters, k);
        update_centroids(dataset, clusters, assignments, k);
    } while (changed > 0);
}

void print_clusters(Cluster clusters[], int k) {
    printf("\nClusters Centroids:\n");
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: (%.2f, %.2f)\n", i, clusters[i].centroid[0], clusters[i].centroid[1]);
    }
}

int main() {
    Dataset dataset = {{{0}}};
    Cluster clusters[MAX_CLUSTERS];
    int k;

    printf("Welcome to the K-Means Clustering Algorithm!\n");
    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);

    if (k < 1 || k > MAX_CLUSTERS) {
        printf("Invalid number of clusters!\n");
        return 1;
    }

    printf("Enter the number of data points (max %d): ", MAX_DATA_POINTS);
    scanf("%d", &dataset.num_points);

    if (dataset.num_points < 1 || dataset.num_points > MAX_DATA_POINTS) {
        printf("Invalid number of data points!\n");
        return 1;
    }

    printf("Enter your data points (x y) format:\n");
    for (int i = 0; i < dataset.num_points; i++) {
        printf("Point %d: ", i + 1);
        scanf("%lf %lf", &dataset.points[i][0], &dataset.points[i][1]);
    }

    initialize_clusters(clusters, k);
    k_means_clustering(&dataset, clusters, k);
    print_clusters(clusters, k);

    return 0;
}