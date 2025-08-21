//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double coordinates[DIMENSIONS];
    int cluster_id;
} Point;

typedef struct {
    double center[DIMENSIONS];
    int size;
} Cluster;

void generate_random_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = (double)(rand() % 100);
        points[i].coordinates[1] = (double)(rand() % 100);
        points[i].cluster_id = -1; // unassigned
    }
}

void initialize_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].center[0] = points[rand() % num_points].coordinates[0];
        clusters[i].center[1] = points[rand() % num_points].coordinates[1];
        clusters[i].size = 0;
    }
}

double euclidean_distance(Point *p, Cluster *c) {
    return sqrt(pow(p->coordinates[0] - c->center[0], 2) + pow(p->coordinates[1] - c->center[1], 2));
}

void assign_clusters(Point points[], Cluster clusters[], int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        for (int j = 0; j < num_clusters; j++) {
            double distance = euclidean_distance(&points[i], &clusters[j]);
            if (distance < min_distance) {
                min_distance = distance;
                points[i].cluster_id = j;
            }
        }
        clusters[points[i].cluster_id].size++;
    }
}

void update_centers(Point points[], Cluster clusters[], int num_points, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double sum[DIMENSIONS] = {0, 0};
        int count = 0;

        for (int j = 0; j < num_points; j++) {
            if (points[j].cluster_id == i) {
                sum[0] += points[j].coordinates[0];
                sum[1] += points[j].coordinates[1];
                count++;
            }
        }
        
        if (count > 0) {
            clusters[i].center[0] = sum[0] / count;
            clusters[i].center[1] = sum[1] / count;
        }
        clusters[i].size = 0; // reset size for next iteration
    }
}

int has_converged(Cluster old_clusters[], Cluster new_clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (old_clusters[i].center[0] != new_clusters[i].center[0] || 
            old_clusters[i].center[1] != new_clusters[i].center[1]) {
            return 0; // not converged
        }
    }
    return 1; // converged
}

void print_clusters(Point points[], int num_points) {
    printf("Point\tCoordinates\tCluster ID\n");
    for (int i = 0; i < num_points; i++) {
        printf("%d\t(%.2f, %.2f)\t%d\n", i+1, points[i].coordinates[0], points[i].coordinates[1], points[i].cluster_id);
    }
}

int main() {
    int num_points = 50;
    int num_clusters = 3;
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    srand(time(NULL));

    generate_random_points(points, num_points);
    initialize_clusters(clusters, num_clusters, points, num_points);
    
    Cluster old_clusters[MAX_CLUSTERS];
    int iteration = 0;

    do {
        iteration++;
        for (int i = 0; i < num_clusters; i++) {
            old_clusters[i] = clusters[i]; // save the old cluster centers
        }
        
        assign_clusters(points, clusters, num_points, num_clusters);
        update_centers(points, clusters, num_points, num_clusters);
        
        printf("Iteration %d complete\n", iteration);
        
    } while (!has_converged(old_clusters, clusters, num_clusters) && iteration < 100);
    
    print_clusters(points, num_points);
    
    return 0;
}