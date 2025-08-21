//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    float coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS]; 
    int num_points;
} Cluster;

float euclidean_distance(Point *p1, Point *p2) {
    float sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(p1->coordinates[i] - p2->coordinates[i], 2);
    }
    return sqrt(sum);
}

void calculate_centroids(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].num_points == 0) continue;
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid.coordinates[j] = 0;
        }
        for (int j = 0; j < clusters[i].num_points; j++) {
            for (int d = 0; d < DIMENSIONS; d++) {
                clusters[i].centroid.coordinates[d] += clusters[i].points[j].coordinates[d];
            }
        }
        for (int d = 0; d < DIMENSIONS; d++) {
            clusters[i].centroid.coordinates[d] /= clusters[i].num_points;
        }
    }
}

int assign_points_to_clusters(Point *points, int num_points, Cluster *clusters, int k) {
    int changed = 0;

    for (int i = 0; i < num_points; i++) {
        float min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < k; j++) {
            float dist = euclidean_distance(&points[i], &clusters[j].centroid);
            if (dist < min_distance) {
                min_distance = dist;
                cluster_index = j;
            }
        }

        if (clusters[cluster_index].num_points < MAX_POINTS) {
            clusters[cluster_index].points[clusters[cluster_index].num_points++] = points[i];
        }

        if (clusters[cluster_index].num_points != 0) { 
            changed = 1;
        }
    }
    
    return changed;
}

void clear_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].num_points = 0;
    }
}

void kmeans(Point *points, int num_points, int k) {
    Cluster clusters[MAX_CLUSTERS];

    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[i]; 
        clusters[i].num_points = 0;
    }

    int changed;
    do {
        clear_clusters(clusters, k);
        changed = assign_points_to_clusters(points, num_points, clusters, k);
        calculate_centroids(clusters, k);
    } while (changed);

    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("Centroid: ");
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%f ", clusters[i].centroid.coordinates[j]);
        }
        printf("\nPoints:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            for (int d = 0; d < DIMENSIONS; d++) {
                printf("%f ", clusters[i].points[j].coordinates[d]);
            }
            printf("\n");
        }
        printf("\n");
    }
}

int main() {
    Point points[MAX_POINTS];
    int num_points = 8;

    // Example Points
    points[0] = (Point){{1.0, 2.0}};
    points[1] = (Point){{1.5, 1.8}};
    points[2] = (Point){{5.0, 8.0}};
    points[3] = (Point){{8.0, 8.0}};
    points[4] = (Point){{1.0, 0.6}};
    points[5] = (Point){{9.0, 11.0}};
    points[6] = (Point){{8.0, 2.0}};
    points[7] = (Point){{10.0, 2.0}};

    int k = 3; // Number of clusters
    kmeans(points, num_points, k);

    return 0;
}