//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.001

typedef struct {
    double x[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    int count;
} Cluster;

void generate_random_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].x[0] = (double)(rand() % 100); // Random x between 0 and 99
        points[i].x[1] = (double)(rand() % 100); // Random y between 0 and 99
    }
}

double calculate_distance(Point *a, Point *b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(a->x[i] - b->x[i], 2);
    }
    return sqrt(sum);
}

void assign_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters, int labels[]) {
    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int assigned_cluster = -1;

        for (int j = 0; j < num_clusters; j++) {
            double distance = calculate_distance(&points[i], &clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                assigned_cluster = j;
            }
        }
        labels[i] = assigned_cluster;
        clusters[assigned_cluster].count++;
    }
}

void update_centroids(Point points[], int num_points, Cluster clusters[], int num_clusters, int labels[]) {
    for (int j = 0; j < num_clusters; j++) {
        clusters[j].centroid.x[0] = 0.0;
        clusters[j].centroid.x[1] = 0.0;
        clusters[j].count = 0;
    }

    for (int i = 0; i < num_points; i++) {
        int cluster_index = labels[i];
        clusters[cluster_index].centroid.x[0] += points[i].x[0];
        clusters[cluster_index].centroid.x[1] += points[i].x[1];
        clusters[cluster_index].count++;
    }

    for (int j = 0; j < num_clusters; j++) {
        if (clusters[j].count > 0) {
            clusters[j].centroid.x[0] /= clusters[j].count;
            clusters[j].centroid.x[1] /= clusters[j].count;
        }
    }
}

int check_convergence(Cluster old_clusters[], Cluster new_clusters[], int num_clusters) {
    for (int j = 0; j < num_clusters; j++) {
        if (calculate_distance(&old_clusters[j].centroid, &new_clusters[j].centroid) > THRESHOLD) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void kmeans(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    int labels[MAX_POINTS];
    Cluster old_clusters[MAX_CLUSTERS];

    // Randomly initialize cluster centroids
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid.x[0] = points[rand() % num_points].x[0];
        clusters[i].centroid.x[1] = points[rand() % num_points].x[1];
        clusters[i].count = 0;
    }

    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        // Store old cluster centroids
        for (int j = 0; j < num_clusters; j++) {
            old_clusters[j] = clusters[j];
        }

        // Assign points to the nearest centroid
        assign_clusters(points, num_points, clusters, num_clusters, labels);

        // Update centroids
        update_centroids(points, num_points, clusters, num_clusters, labels);
        
        // Check for convergence
        if (check_convergence(old_clusters, clusters, num_clusters)) {
            printf("Converged after %d iterations.\n", iteration + 1);
            break;
        }
    }
}

void print_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters, int labels[]) {
    printf("Clusters:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Centroid = (%.2f, %.2f)\n", i, clusters[i].centroid.x[0], clusters[i].centroid.x[1]);
    }

    for (int i = 0; i < num_points; i++) {
        printf("Point (%.2f, %.2f) is in Cluster %d\n", points[i].x[0], points[i].x[1], labels[i]);
    }
}

int main() {
    srand(time(NULL));

    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int num_points = 20;
    int num_clusters = 3;

    generate_random_points(points, num_points);
    kmeans(points, num_points, clusters, num_clusters);
    
    int labels[MAX_POINTS];
    // Assign clusters again for printing
    assign_clusters(points, num_points, clusters, num_clusters, labels);
    print_clusters(points, num_points, clusters, num_clusters, labels);

    return 0;
}