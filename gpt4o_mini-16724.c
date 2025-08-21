//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSION 2

typedef struct {
    double coords[DIMENSION];
    int cluster_id;
} Point;

typedef struct {
    double centroid[DIMENSION];
    int n_points;
} Cluster;

void init_points(Point *points, int n) {
    for (int i = 0; i < n; i++) {
        points[i].coords[0] = (double)(rand() % 100);
        points[i].coords[1] = (double)(rand() % 100);
        points[i].cluster_id = -1; // Unassigned
    }
}

void init_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid[0] = (double)(rand() % 100);
        clusters[i].centroid[1] = (double)(rand() % 100);
        clusters[i].n_points = 0;
    }
}

double euclidean_distance(Point *p, Cluster *c) {
    return sqrt(pow(p->coords[0] - c->centroid[0], 2) + 
                pow(p->coords[1] - c->centroid[1], 2));
}

void assign_clusters(Point *points, Cluster *clusters, int n, int k) {
    for (int i = 0; i < n; i++) {
        double min_dist = INFINITY;
        int cluster_id = -1;

        for (int j = 0; j < k; j++) {
            double dist = euclidean_distance(&points[i], &clusters[j]);
            if (dist < min_dist) {
                min_dist = dist;
                cluster_id = j;
            }
        }

        points[i].cluster_id = cluster_id;
        clusters[cluster_id].n_points++;
    }
}

void update_centroids(Point *points, Cluster *clusters, int n, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid[0] = 0;
        clusters[i].centroid[1] = 0;
        clusters[i].n_points = 0;
    }

    for (int i = 0; i < n; i++) {
        int cluster_id = points[i].cluster_id;
        clusters[cluster_id].centroid[0] += points[i].coords[0];
        clusters[cluster_id].centroid[1] += points[i].coords[1];
        clusters[cluster_id].n_points++;
    }

    for (int i = 0; i < k; i++) {
        if (clusters[i].n_points > 0) {
            clusters[i].centroid[0] /= clusters[i].n_points;
            clusters[i].centroid[1] /= clusters[i].n_points;
        }
    }
}

int clusters_changed(Point *points, Cluster *clusters, int n) {
    for (int i = 0; i < n; i++) {
        int current_id = points[i].cluster_id;
        double min_dist = INFINITY;
        int new_id = -1;

        for (int j = 0; j < MAX_CLUSTERS; j++) {
            if (clusters[j].n_points > 0) {
                double dist = euclidean_distance(&points[i], &clusters[j]);
                if (dist < min_dist) {
                    min_dist = dist;
                    new_id = j;
                }
            }
        }

        if (new_id != current_id) {
            return 1;  // Change detected
        }
    }
    return 0;  // No changes
}

void k_means(Point *points, Cluster *clusters, int n, int k) {
    init_clusters(clusters, k);
    int iterations = 0;

    do {
        iterations++;
        assign_clusters(points, clusters, n, k);
        update_centroids(points, clusters, n, k);
    } while (clusters_changed(points, clusters, n));

    printf("Converged after %d iterations\n", iterations);
}

int main() {
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int n = 20; // Number of points
    int k = 3;  // Number of clusters

    srand(time(0)); // Seed for random number generation
    init_points(points, n);
    k_means(points, clusters, n, k);

    // Output the results
    for (int i = 0; i < n; i++) {
        printf("Point(%f, %f) assigned to Cluster %d\n", 
               points[i].coords[0], points[i].coords[1], points[i].cluster_id);
    }

    for (int i = 0; i < k; i++) {
        printf("Cluster %d Centroid: (%f, %f)\n", 
               i, clusters[i].centroid[0], clusters[i].centroid[1]);
    }

    return 0;
}