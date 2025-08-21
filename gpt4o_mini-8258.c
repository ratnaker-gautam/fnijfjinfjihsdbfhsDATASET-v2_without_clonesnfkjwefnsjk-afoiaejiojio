//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
    int cluster_id;
} Point;

typedef struct {
    double centroid[DIMENSIONS];
    int size;
} Cluster;

void initialize_random_points(Point points[], int n) {
    for (int i = 0; i < n; i++) {
        points[i].coordinates[0] = (double)(rand() % 100);
        points[i].coordinates[1] = (double)(rand() % 100);
        points[i].cluster_id = -1; // Unassigned
    }
}

void initialize_clusters(Cluster clusters[], Point points[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid[0] = points[i].coordinates[0];
        clusters[i].centroid[1] = points[i].coordinates[1];
        clusters[i].size = 0; // No points assigned initially
    }
}

double euclidean_distance(Point *p1, Cluster *c) {
    return sqrt(pow(p1->coordinates[0] - c->centroid[0], 2) + 
                pow(p1->coordinates[1] - c->centroid[1], 2));
}

void assign_points_to_clusters(Point points[], Cluster clusters[], int n, int k) {
    for (int i = 0; i < n; i++) {
        double min_distance = INFINITY;
        int assigned_cluster = -1;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(&points[i], &clusters[j]);
            if (distance < min_distance) {
                min_distance = distance;
                assigned_cluster = j;
            }
        }
        
        points[i].cluster_id = assigned_cluster;
        clusters[assigned_cluster].size++;
    }
}

void update_centroids(Cluster clusters[], Point points[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].size == 0) continue; // Skip empty clusters

        clusters[i].centroid[0] = 0;
        clusters[i].centroid[1] = 0;

        for (int j = 0; j < MAX_POINTS; j++) {
            if (points[j].cluster_id == i) {
                clusters[i].centroid[0] += points[j].coordinates[0];
                clusters[i].centroid[1] += points[j].coordinates[1];
            }
        }

        clusters[i].centroid[0] /= clusters[i].size;
        clusters[i].centroid[1] /= clusters[i].size;
        clusters[i].size = 0; // Reset size for next iteration
    }
}

int clusters_changed(Point points[], Cluster clusters[], int n) {
    for (int i = 0; i < n; i++) {
        if (points[i].cluster_id != clusters[points[i].cluster_id].size) {
            return 1; // There are changes
        }
    }
    return 0; // No changes
}

void kmeans(Point points[], int n, int k) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, points, k);
    int iterations = 0;

    do {
        assign_points_to_clusters(points, clusters, n, k);
        update_centroids(clusters, points, k);
        iterations++;
    } while(clusters_changed(points, clusters, n) && iterations < 100);

    printf("K-Means Clustering completed in %d iterations.\n", iterations);
}

void print_results(Point points[], int n, int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < n; j++) {
            if (points[j].cluster_id == i) {
                printf("(%.2f, %.2f)\n", points[j].coordinates[0], points[j].coordinates[1]);
            }
        }
        printf("\n");
    }
}

int main() {
    int n = MAX_POINTS, k = 3; // We can change the number of clusters
    Point points[MAX_POINTS];

    srand(time(NULL));
    initialize_random_points(points, n);
    
    kmeans(points, n, k);
    print_results(points, n, k);

    return 0;
}