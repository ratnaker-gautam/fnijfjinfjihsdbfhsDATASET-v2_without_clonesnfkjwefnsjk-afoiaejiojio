//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define THRESHOLD 0.001

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int cluster_size;
} Cluster;

void generate_random_points(Point *points, int num_points) {
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coordinates[j] = ((double) rand() / RAND_MAX) * 100;
        }
    }
}

double euclidean_distance(Point *a, Point *b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(b->coordinates[i] - a->coordinates[i], 2);
    }
    return sqrt(sum);
}

void initialize_clusters(Cluster *clusters, int num_clusters, Point *points, int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[rand() % num_points];
        clusters[i].cluster_size = 0;
    }
}

void assign_points_to_clusters(Point *points, Cluster *clusters, int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(&points[i], &clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        clusters[cluster_index].points[clusters[cluster_index].cluster_size++] = points[i];
    }
}

void update_centroids(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].cluster_size == 0) continue;

        double new_centroid[DIMENSIONS] = {0};

        for (int j = 0; j < clusters[i].cluster_size; j++) {
            for (int k = 0; k < DIMENSIONS; k++) {
                new_centroid[k] += clusters[i].points[j].coordinates[k];
            }
        }

        for (int k = 0; k < DIMENSIONS; k++) {
            clusters[i].centroid.coordinates[k] = new_centroid[k] / clusters[i].cluster_size;
        }
    }
}

int has_converged(Cluster *clusters, Cluster *previous_clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (euclidean_distance(&clusters[i].centroid, &previous_clusters[i].centroid) > THRESHOLD) {
            return 0;
        }
    }
    return 1;
}

void reset_clusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].cluster_size = 0;
    }
}

void print_clusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].cluster_size; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    int num_points = 50;
    int num_clusters = 3;

    generate_random_points(points, num_points);
    initialize_clusters(clusters, num_clusters, points, num_points);

    int iterations = 0;
    while (1) {
        iterations++;
        Cluster previous_clusters[MAX_CLUSTERS];
        for (int i = 0; i < num_clusters; i++) {
            previous_clusters[i] = clusters[i];
        }

        reset_clusters(clusters, num_clusters);
        assign_points_to_clusters(points, clusters, num_points, num_clusters);
        update_centroids(clusters, num_clusters);

        if (has_converged(clusters, previous_clusters, num_clusters)) {
            break;
        }
    }

    printf("K-Means Clustering after %d iterations:\n", iterations);
    print_clusters(clusters, num_clusters);

    return 0;
}