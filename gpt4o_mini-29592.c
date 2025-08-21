//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define DIMENSIONS 2
#define K 3 // Number of clusters

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void generate_random_points(Point* points, int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (double)(rand() % 100); // X coordinate
        points[i].coordinates[1] = (double)(rand() % 100); // Y coordinate
    }
}

double euclidean_distance(Point* a, Point* b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(a->coordinates[i] - b->coordinates[i], 2);
    }
    return sqrt(sum);
}

void initialize_clusters(Cluster* clusters) {
    for (int i = 0; i < K; i++) {
        clusters[i].point_count = 0;
    }
}

void calculate_centroids(Cluster* clusters) {
    for (int i = 0; i < K; i++) {
        if (clusters[i].point_count == 0) continue; // Avoid division by zero
        clusters[i].centroid.coordinates[0] = 0.0;
        clusters[i].centroid.coordinates[1] = 0.0;
        
        for (int j = 0; j < clusters[i].point_count; j++) {
            clusters[i].centroid.coordinates[0] += clusters[i].points[j].coordinates[0];
            clusters[i].centroid.coordinates[1] += clusters[i].points[j].coordinates[1];
        }
        
        clusters[i].centroid.coordinates[0] /= clusters[i].point_count;
        clusters[i].centroid.coordinates[1] /= clusters[i].point_count;
    }
}

int assign_points_to_clusters(Point* points, int num_points, Cluster* clusters) {
    int changes = 0;
    for (int i = 0; i < num_points; i++) {
        int best_cluster = -1;
        double min_distance = __DBL_MAX__;

        for (int j = 0; j < K; j++) {
            double distance = euclidean_distance(&points[i], &clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                best_cluster = j;
            }
        }

        // Add point to the best cluster
        if (best_cluster != -1) {
            clusters[best_cluster].points[clusters[best_cluster].point_count++] = points[i];
            changes++;
        }
    }
    return changes;
}

void print_results(Cluster* clusters) {
    for (int i = 0; i < K; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        printf(" Points in this cluster:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    
    Point points[MAX_POINTS];
    Cluster clusters[K];

    generate_random_points(points, MAX_POINTS);
    initialize_clusters(clusters);

    int iterations = 0;
    int point_changes;

    do {
        point_changes = 0;
        for (int i = 0; i < K; i++) {
            clusters[i].point_count = 0; // Resetting the point count for clusters
        }

        // Assign points to clusters
        point_changes = assign_points_to_clusters(points, MAX_POINTS, clusters);
        calculate_centroids(clusters);
        iterations++;

    } while(point_changes > 0 && iterations < 100);

    print_results(clusters);

    return 0;
}