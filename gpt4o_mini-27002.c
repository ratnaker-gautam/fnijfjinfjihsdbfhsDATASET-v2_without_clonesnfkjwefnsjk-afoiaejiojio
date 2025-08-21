//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 100 // Number of data points
#define K 3   // Number of clusters
#define DIM 2 // Dimension of data points

typedef struct {
    double coordinates[DIM];
} Point;

typedef struct {
    Point centroid;
    int count;
    Point *points;
} Cluster;

double euclideanDistance(Point a, Point b) {
    double sum = 0.0;
    for (int i = 0; i < DIM; i++) {
        sum += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(sum);
}

void initializePoints(Point *points) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < DIM; j++) {
            points[i].coordinates[j] = (double)(rand() % 100) / 10.0; // Random points
        }
    }
}

void initializeClusters(Cluster *clusters) {
    for (int i = 0; i < K; i++) {
        for (int j = 0; j < DIM; j++) {
            clusters[i].centroid.coordinates[j] = (double)(rand() % 100) / 10.0; // Random centroids
        }
        clusters[i].count = 0;
        clusters[i].points = malloc(N * sizeof(Point));
    }
}

void assignPointsToClusters(Point *points, Cluster *clusters) {
    for (int i = 0; i < N; i++) {
        double minDistance = INFINITY;
        int clusterIndex = 0;

        for (int j = 0; j < K; j++) {
            double distance = euclideanDistance(points[i], clusters[j].centroid);
            if (distance < minDistance) {
                minDistance = distance;
                clusterIndex = j;
            }
        }

        clusters[clusterIndex].points[clusters[clusterIndex].count] = points[i];
        clusters[clusterIndex].count++;
    }
}

void updateCentroids(Cluster *clusters) {
    for (int i = 0; i < K; i++) {
        double sum[DIM] = {0.0};
        for (int j = 0; j < clusters[i].count; j++) {
            for (int d = 0; d < DIM; d++) {
                sum[d] += clusters[i].points[j].coordinates[d];
            }
        }

        if (clusters[i].count > 0) {
            for (int d = 0; d < DIM; d++) {
                clusters[i].centroid.coordinates[d] = sum[d] / clusters[i].count;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Point points[N];
    Cluster clusters[K];

    initializePoints(points);
    initializeClusters(clusters);

    for (int i = 0; i < 10; i++) { // Iterate 10 times
        for (int j = 0; j < K; j++) {
            clusters[j].count = 0; // Reset count
        }

        assignPointsToClusters(points, clusters);
        updateCentroids(clusters);
    }

    for (int i = 0; i < K; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (");
        for (int d = 0; d < DIM; d++) {
            printf("%lf", clusters[i].centroid.coordinates[d]);
            if (d < DIM - 1) printf(", ");
        }
        printf(")\n");
        printf(" Points in cluster:\n");
        for (int j = 0; j < clusters[i].count; j++) {
            printf("  (");
            for (int d = 0; d < DIM; d++) {
                printf("%lf", clusters[i].points[j].coordinates[d]);
                if (d < DIM - 1) printf(", ");
            }
            printf(")\n");
        }
    }

    for (int i = 0; i < K; i++) {
        free(clusters[i].points);
    }

    return 0;
}