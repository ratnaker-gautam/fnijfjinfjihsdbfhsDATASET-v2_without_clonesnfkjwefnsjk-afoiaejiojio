//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    double x[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int size;
    Point points[MAX_POINTS];
} Cluster;

void initPoints(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].x[j] = rand() % 100 + 1; // Random points between 1 and 100
        }
    }
}

double distance(Point a, Point b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += (a.x[i] - b.x[i]) * (a.x[i] - b.x[i]);
    }
    return sqrt(sum);
}

void calculateCentroid(Cluster* cluster) {
    for (int j = 0; j < DIMENSIONS; j++) {
        cluster->centroid.x[j] = 0.0;
    }
    for (int i = 0; i < cluster->size; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            cluster->centroid.x[j] += cluster->points[i].x[j];
        }
    }
    for (int j = 0; j < DIMENSIONS; j++) {
        cluster->centroid.x[j] /= cluster->size;
    }
}

int assignClusters(Point points[], Cluster clusters[], int num_points, int num_clusters) {
    int changed = 0;
    
    for (int i = 0; i < num_points; i++) {
        int best_cluster = -1;
        double best_distance = INFINITY;

        for (int j = 0; j < num_clusters; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < best_distance) {
                best_distance = dist;
                best_cluster = j;
            }
        }

        if (best_cluster != -1) {
            if (clusters[best_cluster].size == 0 || 
                (clusters[best_cluster].points[clusters[best_cluster].size - 1].x[0] != points[i].x[0] /* Ensure points are not already the same */)) {
                clusters[best_cluster].points[clusters[best_cluster].size++] = points[i];
                changed = 1;
            }
        }
    }
    
    return changed;
}

void kMeans(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    srand(time(NULL));

    // Initialize random centroids
    for (int j = 0; j < num_clusters; j++) {
        clusters[j].centroid = points[rand() % num_points];
        clusters[j].size = 0;
    }

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        // Reset clusters
        for (int j = 0; j < num_clusters; j++) {
            clusters[j].size = 0;
        }

        // Assign points to clusters
        if (!assignClusters(points, clusters, num_points, num_clusters)) {
            break; // No changes, clustering is stable
        }

        // Calculate new centroids
        for (int j = 0; j < num_clusters; j++) {
            if (clusters[j].size > 0) {
                calculateCentroid(&clusters[j]);
            }
        }
    }
}

void printClusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d (Size: %d): Centroid: (", i, clusters[i].size);
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%lf", clusters[i].centroid.x[j]);
            if (j < DIMENSIONS - 1) printf(", ");
        }
        printf(")\nPoints:\n");
        for (int j = 0; j < clusters[i].size; j++) {
            printf("  (");
            for (int k = 0; k < DIMENSIONS; k++) {
                printf("%lf", clusters[i].points[j].x[k]);
                if (k < DIMENSIONS - 1) printf(", ");
            }
            printf(")\n");
        }
        printf("\n");
    }
}

int main() {
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int num_points = 20; // Number of points to generate
    int num_clusters = 3; // Desired number of clusters

    initPoints(points, num_points);
    kMeans(points, num_points, clusters, num_clusters);
    printClusters(clusters, num_clusters);

    return 0;
}