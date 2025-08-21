//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point center;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void initialize_points(Point *points, int num_points);
void initialize_clusters(Cluster *clusters, int num_clusters, Point *points, int num_points);
double calculate_distance(Point a, Point b);
void assign_points_to_clusters(Point *points, int num_points, Cluster *clusters, int num_clusters);
void update_cluster_centers(Cluster *clusters, int num_clusters);
int clusters_changed(Cluster *clusters, Cluster *old_clusters, int num_clusters);
void k_means(Point *points, int num_points, Cluster *clusters, int num_clusters);
void print_clusters(Cluster *clusters, int num_clusters);

int main() {
    srand(time(0)); // Seed for random number generation
    
    int num_points = 20; // Total number of data points
    int num_clusters = 3; // Number of clusters (k)

    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    initialize_points(points, num_points);
    initialize_clusters(clusters, num_clusters, points, num_points);
    k_means(points, num_points, clusters, num_clusters);
    print_clusters(clusters, num_clusters);

    return 0;
}

void initialize_points(Point *points, int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (double)(rand() % 100);
        points[i].coordinates[1] = (double)(rand() % 100);
    }
}

void initialize_clusters(Cluster *clusters, int num_clusters, Point *points, int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        int rand_index = rand() % num_points;
        clusters[i].center = points[rand_index];
        clusters[i].point_count = 0;
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + pow(a.coordinates[1] - b.coordinates[1], 2));
}

void assign_points_to_clusters(Point *points, int num_points, Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].point_count = 0; // Reset point count
    }

    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int closest_cluster = 0;

        for (int j = 0; j < num_clusters; j++) {
            double distance = calculate_distance(points[i], clusters[j].center);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }

        clusters[closest_cluster].points[clusters[closest_cluster].point_count++] = points[i];
    }
}

void update_cluster_centers(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].point_count > 0) {
            double new_x = 0;
            double new_y = 0;
            
            for (int j = 0; j < clusters[i].point_count; j++) {
                new_x += clusters[i].points[j].coordinates[0];
                new_y += clusters[i].points[j].coordinates[1];
            }
            
            clusters[i].center.coordinates[0] = new_x / clusters[i].point_count;
            clusters[i].center.coordinates[1] = new_y / clusters[i].point_count;
        }
    }
}

int clusters_changed(Cluster *clusters, Cluster *old_clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (calculate_distance(clusters[i].center, old_clusters[i].center) > 1e-5) {
            return 1; // Clusters have changed
        }
    }
    return 0; // Clusters remain the same
}

void k_means(Point *points, int num_points, Cluster *clusters, int num_clusters) {
    Cluster old_clusters[MAX_CLUSTERS];
    int iterations = 0;

    do {
        // Store old centers
        for (int i = 0; i < num_clusters; i++) {
            old_clusters[i] = clusters[i];
        }

        assign_points_to_clusters(points, num_points, clusters, num_clusters);
        update_cluster_centers(clusters, num_clusters);
        
        iterations++;
    } while (iterations < MAX_ITERATIONS && clusters_changed(clusters, old_clusters, num_clusters));
}

void print_clusters(Cluster *clusters, int num_clusters) {
    printf("Clusters:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Center(%.2f, %.2f) Points: ", i + 1, clusters[i].center.coordinates[0], clusters[i].center.coordinates[1]);
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("(%.2f, %.2f) ", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }
}