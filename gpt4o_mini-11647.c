//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define DIMENSIONS 2
#define K 3 // Number of clusters

typedef struct {
    double coords[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point *points;
    int points_count;
} Cluster;

void generate_random_points(Point *points, int count);
void init_clusters(Cluster *clusters, int k);
void assign_points_to_clusters(Point *points, Cluster *clusters, int point_count, int k);
void compute_centroids(Cluster *clusters, int k);
double euclidean_distance(Point *p1, Point *p2);
void print_clusters(Cluster *clusters, int k);
void free_clusters(Cluster *clusters, int k);
int have_clusters_converged(Cluster *clusters, Cluster *prev_clusters, int k);

int main() {
    srand(time(0));
    Point points[MAX_POINTS];
    Cluster clusters[K], prev_clusters[K];
    
    generate_random_points(points, MAX_POINTS);
    init_clusters(clusters, K);
    
    int iterations = 0;
    while (1) {
        assign_points_to_clusters(points, clusters, MAX_POINTS, K);
        compute_centroids(clusters, K);
        
        if (have_clusters_converged(clusters, prev_clusters, K)) {
            break;
        }

        for (int i = 0; i < K; i++) {
            prev_clusters[i] = clusters[i];
        }
        
        iterations++;
        printf("Iteration %d completed.\n", iterations);
    }
    
    printf("K-Means Clustering completed in %d iterations.\n", iterations);
    print_clusters(clusters, K);
    free_clusters(clusters, K);
    
    return 0;
}

void generate_random_points(Point *points, int count) {
    for (int i = 0; i < count; i++) {
        points[i].coords[0] = (double)(rand() % 100);
        points[i].coords[1] = (double)(rand() % 100);
    }
}

void init_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].points_count = 0;
        clusters[i].points = NULL;
        clusters[i].centroid.coords[0] = (double)(rand() % 100);
        clusters[i].centroid.coords[1] = (double)(rand() % 100);
    }
}

void assign_points_to_clusters(Point *points, Cluster *clusters, int point_count, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].points_count = 0;
        clusters[i].points = realloc(clusters[i].points, point_count * sizeof(Point));
    }

    for (int i = 0; i < point_count; i++) {
        double min_distance = INFINITY;
        int cluster_index = 0;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(&points[i], &clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].points_count++] = points[i];
    }
}

void compute_centroids(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].points_count == 0) continue;

        double sum_coords[DIMENSIONS] = {0};
        for (int j = 0; j < clusters[i].points_count; j++) {
            sum_coords[0] += clusters[i].points[j].coords[0];
            sum_coords[1] += clusters[i].points[j].coords[1];
        }

        clusters[i].centroid.coords[0] = sum_coords[0] / clusters[i].points_count;
        clusters[i].centroid.coords[1] = sum_coords[1] / clusters[i].points_count;
    }
}

double euclidean_distance(Point *p1, Point *p2) {
    return sqrt(pow(p1->coords[0] - p2->coords[0], 2) + pow(p1->coords[1] - p2->coords[1], 2));
}

void print_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf("Centroid: (%.2f, %.2f)\n", clusters[i].centroid.coords[0], clusters[i].centroid.coords[1]);
        for (int j = 0; j < clusters[i].points_count; j++) {
            printf("    Point: (%.2f, %.2f)\n", clusters[i].points[j].coords[0], clusters[i].points[j].coords[1]);
        }
    }
}

int have_clusters_converged(Cluster *clusters, Cluster *prev_clusters, int k) {
    for (int i = 0; i < k; i++) {
        if (euclidean_distance(&clusters[i].centroid, &prev_clusters[i].centroid) > 0.001) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void free_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        free(clusters[i].points);
    }
}