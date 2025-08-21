//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define DIMENSIONS 2
#define MAX_ITERATIONS 100

typedef struct {
    float coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

void initialize_clusters(Cluster clusters[], int k, Point points[], int num_points) {
    srand(time(NULL));
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % num_points];
        clusters[i].num_points = 0;
    }
}

float calculate_distance(Point a, Point b) {
    float distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(distance);
}

void assign_points_to_clusters(Point points[], int num_points, Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].num_points = 0; // Resetting cluster point count
    }
    
    for (int i = 0; i < num_points; i++) {
        float min_distance = INFINITY;
        int closest_cluster = 0;

        for (int j = 0; j < k; j++) {
            float distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].points[clusters[closest_cluster].num_points++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].num_points == 0) continue; // Prevent division by zero
        for (int j = 0; j < DIMENSIONS; j++) {
            float sum = 0.0;
            for (int l = 0; l < clusters[i].num_points; l++) {
                sum += clusters[i].points[l].coordinates[j];
            }
            clusters[i].centroid.coordinates[j] = sum / clusters[i].num_points;
        }
    }
}

int clusters_changed(Cluster clusters[], Cluster previous_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (calculate_distance(clusters[i].centroid, previous_clusters[i].centroid) > 1e-4) {
            return 1; // Clusters have changed
        }
    }
    return 0; // No change in clusters
}

void print_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d Centroid:\n", i+1);
        printf("(%f, %f)\n", clusters[i].centroid.coordinates[0], clusters[i].centroid.coordinates[1]);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%f, %f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }
}

int main() {
    int k = 3; // Number of clusters
    Point points[MAX_POINTS] = {
        {{1.0, 2.0}}, {{1.5, 1.8}}, {{5.0, 8.0}}, {{8.0, 8.0}}, 
        {{1.0, 0.6}}, {{9.0, 11.0}}, {{8.0, 2.0}}, {{10.0, 2.0}}
    };
    int num_points = 8;

    Cluster clusters[k];
    initialize_clusters(clusters, k, points, num_points);

    printf("🌌 Initial Clusters 🌌\n");
    print_clusters(clusters, k);

    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        Cluster previous_clusters[k];
        for (int i = 0; i < k; i++) {
            previous_clusters[i] = clusters[i];
        }

        assign_points_to_clusters(points, num_points, clusters, k);
        update_centroids(clusters, k);

        if (!clusters_changed(clusters, previous_clusters, k)) {
            printf("🌀 Convergence reached after %d iterations! 🌀\n", iteration + 1);
            break;
        }
    }

    printf("✨ Final Clusters ✨\n");
    print_clusters(clusters, k);

    return 0;
}