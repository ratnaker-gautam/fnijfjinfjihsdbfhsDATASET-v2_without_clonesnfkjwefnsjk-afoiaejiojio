//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_POINTS 100
#define NUM_CLUSTERS 3
#define MAX_ITERATIONS 100
#define RANDOM_RANGE 100.0

typedef struct {
    float x;
    float y;
} Point;

typedef struct {
    float x;
    float y;
    int count;
} Cluster;

float euclidean_distance(Point a, Cluster b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initialize_points(Point *points, int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].x = (float)(rand() % (int)RANDOM_RANGE);
        points[i].y = (float)(rand() % (int)RANDOM_RANGE);
    }
}

void initialize_clusters(Cluster *clusters, int num_clusters, Point *points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].x = points[rand() % NUM_POINTS].x;
        clusters[i].y = points[rand() % NUM_POINTS].y;
        clusters[i].count = 0;
    }
}

void assign_points_to_clusters(Point *points, Cluster *clusters, int *assignments, int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        float min_distance = INFINITY;
        int cluster_index = -1;
        
        for (int j = 0; j < num_clusters; j++) {
            float distance = euclidean_distance(points[i], clusters[j]);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        assignments[i] = cluster_index;
        clusters[cluster_index].count++;
    }
}

void update_clusters(Cluster *clusters, Point *points, int *assignments, int num_points, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].x = 0;
        clusters[i].y = 0;
        clusters[i].count = 0;
    }
    
    for (int i = 0; i < num_points; i++) {
        int index = assignments[i];
        clusters[index].x += points[i].x;
        clusters[index].y += points[i].y;
        clusters[index].count++;
    }
    
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].count > 0) {
            clusters[i].x /= clusters[i].count;
            clusters[i].y /= clusters[i].count;
        }
    }
}

int clusters_changed(Cluster *old_clusters, Cluster *new_clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (old_clusters[i].x != new_clusters[i].x || old_clusters[i].y != new_clusters[i].y) {
            return 1;
        }
    }
    return 0;
}

void print_results(Point *points, int *assignments, Cluster *clusters, int num_points, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Center (%f, %f)\n", i, clusters[i].x, clusters[i].y);
        printf("Points: ");
        for (int j = 0; j < num_points; j++) {
            if (assignments[j] == i) {
                printf("(%f, %f) ", points[j].x, points[j].y);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Point points[NUM_POINTS];
    Cluster clusters[NUM_CLUSTERS];
    int assignments[NUM_POINTS];

    initialize_points(points, NUM_POINTS);
    initialize_clusters(clusters, NUM_CLUSTERS, points);

    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        int assignments_changed = 0;

        // Step 1: Assign points to the nearest cluster
        assign_points_to_clusters(points, clusters, assignments, NUM_POINTS, NUM_CLUSTERS);
        
        // Step 2: Save old cluster positions
        Cluster old_clusters[NUM_CLUSTERS];
        for (int i = 0; i < NUM_CLUSTERS; i++) {
            old_clusters[i] = clusters[i];
        }

        // Step 3: Update cluster centers
        update_clusters(clusters, points, assignments, NUM_POINTS, NUM_CLUSTERS);
        
        // Step 4: Check if the clusters have changed
        if (!clusters_changed(old_clusters, clusters, NUM_CLUSTERS)) {
            printf("Clusters stable after %d iterations.\n", iteration + 1);
            break;
        }
    }

    print_results(points, assignments, clusters, NUM_POINTS, NUM_CLUSTERS);

    return 0;
}