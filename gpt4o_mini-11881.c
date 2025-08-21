//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define MAX_ITERATIONS 100
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point center;
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

void initialize_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (double)(rand() % 100); // X coordinate
        points[i].coordinates[1] = (double)(rand() % 100); // Y coordinate
    }
}

void initialize_clusters(Cluster clusters[], int k, Point points[], int num_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].center = points[i % num_points];
        clusters[i].num_points = 0;
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) + 
                pow(a.coordinates[1] - b.coordinates[1], 2));
}

void assign_points_to_clusters(Cluster clusters[], int k, Point points[], int num_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].num_points = 0; // Reset point count
    }

    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int assigned_cluster = -1;

        for (int j = 0; j < k; j++) {
            double distance = calculate_distance(points[i], clusters[j].center);
            if (distance < min_distance) {
                min_distance = distance;
                assigned_cluster = j;
            }
        }

        clusters[assigned_cluster].points[clusters[assigned_cluster].num_points++] = points[i];
    }
}

void update_cluster_centers(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0, sum_y = 0;

        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].coordinates[0];
            sum_y += clusters[i].points[j].coordinates[1];
        }

        if (clusters[i].num_points > 0) {
            clusters[i].center.coordinates[0] = sum_x / clusters[i].num_points;
            clusters[i].center.coordinates[1] = sum_y / clusters[i].num_points;
        }
    }
}

void print_results(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d Center: (%lf, %lf) - Points:\n", i+1, 
               clusters[i].center.coordinates[0], clusters[i].center.coordinates[1]);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("\t(%lf, %lf)\n", clusters[i].points[j].coordinates[0],
                   clusters[i].points[j].coordinates[1]);
        }
    }
}

int main() {
    srand(time(NULL));
    
    Point points[MAX_POINTS];
    const int num_points = 30; // Total number of points
    const int k = 3;           // Number of clusters
    
    initialize_points(points, num_points);
    
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k, points, num_points);

    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        assign_points_to_clusters(clusters, k, points, num_points);
        update_cluster_centers(clusters, k);
    }

    print_results(clusters, k);
    
    return 0;
}