//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSION 2
#define THRESHOLD 0.01

typedef struct {
    double coordinates[DIMENSION];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

double distance(Point a, Point b) {
    double sum = 0.0;
    for(int i = 0; i < DIMENSION; i++) {
        sum += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(sum);
}

void initialize_centroids(Cluster clusters[], int k) {
    for(int i = 0; i < k; i++) {
        for(int j = 0; j < DIMENSION; j++) {
            clusters[i].centroid.coordinates[j] = (rand() % 100) / 10.0; // Random initialization
        }
        clusters[i].num_points = 0;
    }
}

void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int k) {
    for(int i = 0; i < num_points; i++) {
        double min_dist = INFINITY;
        int cluster_index = 0;

        for(int j = 0; j < k; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if(dist < min_dist) {
                min_dist = dist;
                cluster_index = j;
            }
        }
        clusters[cluster_index].points[clusters[cluster_index].num_points++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for(int i = 0; i < k; i++) {
        for(int j = 0; j < DIMENSION; j++) {
            clusters[i].centroid.coordinates[j] = 0;
        }
        for(int j = 0; j < clusters[i].num_points; j++) {
            for(int d = 0; d < DIMENSION; d++) {
                clusters[i].centroid.coordinates[d] += clusters[i].points[j].coordinates[d];
            }
        }
        for(int d = 0; d < DIMENSION; d++) {
            if (clusters[i].num_points > 0) {
                clusters[i].centroid.coordinates[d] /= clusters[i].num_points;
            }
        }
    }
}

int main() {
    srand(time(0));
    
    // Setup points
    int num_points = 30;
    Point points[MAX_POINTS];
    for(int i = 0; i < num_points; i++) {
        for(int j = 0; j < DIMENSION; j++) {
            points[i].coordinates[j] = rand() % 100 / 10.0; // generate points between 0 and 10
        }
    }

    // Initialize clusters
    int k = 3; // Number of clusters
    Cluster clusters[MAX_CLUSTERS];
    initialize_centroids(clusters, k);

    // K-means clustering process
    int iterations = 0;
    double centroid_shift;
    
    do {
        // Reset clusters
        for(int i = 0; i < k; i++) {
            clusters[i].num_points = 0;
        }
        
        // Assign points to the closest cluster
        assign_points_to_clusters(points, num_points, clusters, k);
        
        centroid_shift = 0.0;
        for(int i = 0; i < k; i++) {
            Point old_centroid = clusters[i].centroid;
            update_centroids(clusters, k);
            centroid_shift += distance(old_centroid, clusters[i].centroid);
        }
        iterations++;
    } while (centroid_shift > THRESHOLD && iterations < 100);

    // Output the clusters
    for(int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid (", i + 1);
        for(int d = 0; d < DIMENSION; d++) {
            printf("%.2f", clusters[i].centroid.coordinates[d]);
            if (d < DIMENSION - 1) {
                printf(", ");
            }
        }
        printf(") with %d points:\n", clusters[i].num_points);
        for(int j = 0; j < clusters[i].num_points; j++) {
            printf("   Point (");
            for(int d = 0; d < DIMENSION; d++) {
                printf("%.2f", clusters[i].points[j].coordinates[d]);
                if (d < DIMENSION - 1) {
                    printf(", ");
                }
            }
            printf(")\n");
        }
    }

    return 0;
}