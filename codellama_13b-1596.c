//Code Llama-13B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <float.h>

#define MAX_DIM 10
#define MAX_CLUSTERS 10
#define MAX_SAMPLES 1000

typedef struct {
    double x[MAX_DIM];
} Point;

typedef struct {
    Point center;
    double radius;
    int n_samples;
} Cluster;

void init_point(Point *p, double x[MAX_DIM]) {
    for (int i = 0; i < MAX_DIM; i++) {
        p->x[i] = x[i];
    }
}

void init_cluster(Cluster *c, Point center, double radius) {
    c->center = center;
    c->radius = radius;
    c->n_samples = 0;
}

double euclidean_distance(Point p1, Point p2) {
    double sum = 0;
    for (int i = 0; i < MAX_DIM; i++) {
        sum += pow(p1.x[i] - p2.x[i], 2);
    }
    return sqrt(sum);
}

void kmeans(Point *samples, int n_samples, int k, Cluster *clusters) {
    // Initialize clusters
    for (int i = 0; i < k; i++) {
        init_cluster(&clusters[i], samples[i], DBL_MAX);
    }

    // Assign samples to clusters
    for (int i = 0; i < n_samples; i++) {
        double min_dist = DBL_MAX;
        int min_cluster = 0;
        for (int j = 0; j < k; j++) {
            double dist = euclidean_distance(samples[i], clusters[j].center);
            if (dist < min_dist) {
                min_dist = dist;
                min_cluster = j;
            }
        }
        clusters[min_cluster].n_samples++;
    }

    // Update cluster centers
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < MAX_DIM; j++) {
            clusters[i].center.x[j] /= clusters[i].n_samples;
        }
    }
}

int main() {
    // Generate sample data
    Point samples[MAX_SAMPLES];
    for (int i = 0; i < MAX_SAMPLES; i++) {
        for (int j = 0; j < MAX_DIM; j++) {
            samples[i].x[j] = (double)rand() / RAND_MAX;
        }
    }

    // Run k-means algorithm
    Cluster clusters[MAX_CLUSTERS];
    kmeans(samples, MAX_SAMPLES, MAX_CLUSTERS, clusters);

    // Print cluster results
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        printf("Cluster %d: center = ", i);
        for (int j = 0; j < MAX_DIM; j++) {
            printf("%f, ", clusters[i].center.x[j]);
        }
        printf("radius = %f, n_samples = %d\n", clusters[i].radius, clusters[i].n_samples);
    }

    return 0;
}