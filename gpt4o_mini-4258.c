//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define THRESHOLD 0.01

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

double euclidean_distance(Point a, Point b) {
    double distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += (a.coordinates[i] - b.coordinates[i]) * (a.coordinates[i] - b.coordinates[i]);
    }
    return sqrt(distance);
}

void initialize_points(Point points[], int count) {
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coordinates[j] = (double)(rand() % 100) / 10; // Range [0.0, 10.0)
        }
    }
}

void initialize_clusters(Cluster clusters[], int count, Point points[], int point_count) {
    for (int i = 0; i < count; i++) {
        clusters[i].centroid = points[i]; // Initialize centroids as first points
        clusters[i].point_count = 0;
    }
}

void assign_points_to_clusters(Point points[], int point_count, Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        clusters[i].point_count = 0; // Reset count for point assignment
    }

    for (int i = 0; i < point_count; i++) {
        double min_distance = __DBL_MAX__;
        int closest_cluster = -1;
        
        for (int j = 0; j < cluster_count; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].points[clusters[closest_cluster].point_count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        if (clusters[i].point_count == 0) continue; // Avoid division by zero
        for (int j = 0; j < DIMENSIONS; j++) {
            double sum = 0.0;
            for (int k = 0; k < clusters[i].point_count; k++) {
                sum += clusters[i].points[k].coordinates[j];
            }
            clusters[i].centroid.coordinates[j] = sum / clusters[i].point_count;
        }
    }
}

int are_centroids_stable(Cluster old_clusters[], Cluster new_clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        if (euclidean_distance(old_clusters[i].centroid, new_clusters[i].centroid) > THRESHOLD) {
            return 0; // Centroids have changed
        }
    }
    return 1; // Centroids are stable
}

void print_clusters(Cluster clusters[], int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (");
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%lf", clusters[i].centroid.coordinates[j]);
            if (j < DIMENSIONS - 1) printf(", ");
        }
        printf(")\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  Point: (");
            for (int k = 0; k < DIMENSIONS; k++) {
                printf("%lf", clusters[i].points[j].coordinates[k]);
                if (k < DIMENSIONS - 1) printf(", ");
            }
            printf(")\n");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int point_count = 20;
    int cluster_count = 5;

    // Initializing points
    initialize_points(points, point_count);
    
    // Initializing clusters
    initialize_clusters(clusters, cluster_count, points, point_count);
    
    Cluster previous_clusters[MAX_CLUSTERS];
    
    do {
        for (int i = 0; i < cluster_count; i++) {
            previous_clusters[i] = clusters[i]; // Save previous centroids
            clusters[i].point_count = 0;         // Clear previous points
        }

        assign_points_to_clusters(points, point_count, clusters, cluster_count);
        update_centroids(clusters, cluster_count);

    } while (!are_centroids_stable(previous_clusters, clusters, cluster_count));

    // Print the final clusters
    print_clusters(clusters, cluster_count);

    return 0;
}