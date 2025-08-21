//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    double coordinates[DIMENSIONS];
    int cluster_id;
} DataPoint;

typedef struct {
    double centroid[DIMENSIONS];
    int count;
} Cluster;

void initialize_data(DataPoint *data, int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        data[i].coordinates[0] = (double)(rand() % 100);
        data[i].coordinates[1] = (double)(rand() % 100);
        data[i].cluster_id = -1; // Not assigned yet
    }
}

void initialize_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid[0] = (double)(rand() % 100);
        clusters[i].centroid[1] = (double)(rand() % 100);
        clusters[i].count = 0;
    }
}

double distance(DataPoint *point, Cluster *cluster) {
    return sqrt(pow(point->coordinates[0] - cluster->centroid[0], 2) +
                pow(point->coordinates[1] - cluster->centroid[1], 2));
}

void assign_clusters(DataPoint *data, Cluster *clusters, int n, int k) {
    for (int i = 0; i < n; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < k; j++) {
            double dist = distance(&data[i], &clusters[j]);
            if (dist < min_distance) {
                min_distance = dist;
                cluster_index = j;
            }
        }

        data[i].cluster_id = cluster_index;
        clusters[cluster_index].count++;
    }
}

void update_centroids(DataPoint *data, Cluster *clusters, int n, int k) {
    for (int j = 0; j < k; j++) {
        clusters[j].centroid[0] = 0;
        clusters[j].centroid[1] = 0;
        clusters[j].count = 0;
    }

    for (int i = 0; i < n; i++) {
        int cluster_index = data[i].cluster_id;
        clusters[cluster_index].centroid[0] += data[i].coordinates[0];
        clusters[cluster_index].centroid[1] += data[i].coordinates[1];
        clusters[cluster_index].count++;
    }

    for (int j = 0; j < k; j++) {
        if (clusters[j].count > 0) {
            clusters[j].centroid[0] /= clusters[j].count;
            clusters[j].centroid[1] /= clusters[j].count;
        }
    }
}

int has_converged(Cluster *old_clusters, Cluster *clusters, int k) {
    for (int j = 0; j < k; j++) {
        if (old_clusters[j].centroid[0] != clusters[j].centroid[0] ||
            old_clusters[j].centroid[1] != clusters[j].centroid[1]) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void kmeans(DataPoint *data, int n, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k);

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        Cluster old_clusters[MAX_CLUSTERS];
        for (int j = 0; j < k; j++) {
            old_clusters[j] = clusters[j]; // Store the old centroids
        }

        assign_clusters(data, clusters, n, k);
        update_centroids(data, clusters, n, k);

        if (has_converged(old_clusters, clusters, k)) {
            printf("Converged after %d iterations.\n", iter + 1);
            break;
        }
    }

    // Output the clusters
    for (int j = 0; j < k; j++) {
        printf("Cluster %d centroid: (%f, %f)\n", j, clusters[j].centroid[0], clusters[j].centroid[1]);
    }
    for (int i = 0; i < n; i++) {
        printf("Data Point %d is in cluster %d\n", i, data[i].cluster_id);
    }
}

int main() {
    int n, k;

    printf("Enter number of data points: ");
    scanf("%d", &n);
    if (n > MAX_POINTS) {
        printf("Exceeded maximum number of points (%d).\n", MAX_POINTS);
        return 1;
    }

    printf("Enter number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);
    if (k > MAX_CLUSTERS) {
        printf("Exceeded maximum number of clusters (%d).\n", MAX_CLUSTERS);
        return 1;
    }

    DataPoint data[MAX_POINTS];
    initialize_data(data, n);
    
    kmeans(data, n, k);

    return 0;
}