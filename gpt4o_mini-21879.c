//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_DATA_POINTS 100
#define DIMENSIONS 3
#define CLUSTERS 5

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point* points;
    int num_points;
} Cluster;

double random_double() {
    return (double)rand() / RAND_MAX * 10.0; // Range between 0 and 10
}

void initialize_clusters(Cluster* clusters) {
    for (int i = 0; i < CLUSTERS; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid.coordinates[j] = random_double();
        }
        clusters[i].points = (Point*)malloc(MAX_DATA_POINTS * sizeof(Point));
        clusters[i].num_points = 0;
    }
}

double euclidean_distance(Point p1, Point p2) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(p1.coordinates[i] - p2.coordinates[i], 2);
    }
    return sqrt(sum);
}

int assign_to_clusters(Point* data, int num_points, Cluster* clusters) {
    int changes = 0;
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int assigned_cluster = -1;
        for (int j = 0; j < CLUSTERS; j++) {
            double distance = euclidean_distance(data[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                assigned_cluster = j;
            }
        }
        if (clusters[assigned_cluster].num_points < MAX_DATA_POINTS) {
            clusters[assigned_cluster].points[clusters[assigned_cluster].num_points++] = data[i];
            changes++;
        }
    }
    return changes;
}

void update_centroids(Cluster* clusters) {
    for (int i = 0; i < CLUSTERS; i++) {
        if (clusters[i].num_points == 0) continue;

        for (int j = 0; j < DIMENSIONS; j++) {
            double sum = 0.0;
            for (int k = 0; k < clusters[i].num_points; k++) {
                sum += clusters[i].points[k].coordinates[j];
            }
            clusters[i].centroid.coordinates[j] = sum / clusters[i].num_points;
        }
        clusters[i].num_points = 0; // Reset for next iteration
    }
}

void print_clusters(Cluster* clusters) {
    for (int i = 0; i < CLUSTERS; i++) {
        printf("Cluster %d - Centroid: (", i);
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%lf", clusters[i].centroid.coordinates[j]);
            if (j < DIMENSIONS - 1) printf(", ");
        }
        printf(")\n");
    }
}

int main() {
    srand(time(NULL));
    Point data[MAX_DATA_POINTS];

    // Generate surreal data points
    for (int i = 0; i < MAX_DATA_POINTS; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            data[i].coordinates[j] = random_double();
        }
    }

    Cluster clusters[CLUSTERS];
    initialize_clusters(clusters);
    
    int iterations = 0;
    while (1) {
        iterations++;
        int changes = assign_to_clusters(data, MAX_DATA_POINTS, clusters);
        update_centroids(clusters);
        printf("Iteration %d - Changes: %d\n", iterations, changes);

        if (changes == 0) {
            break; // No changes means clustering is complete
        }
    }

    print_clusters(clusters);

    // Clean up allocated memory
    for (int i = 0; i < CLUSTERS; i++) {
        free(clusters[i].points);
    }

    return 0;
}