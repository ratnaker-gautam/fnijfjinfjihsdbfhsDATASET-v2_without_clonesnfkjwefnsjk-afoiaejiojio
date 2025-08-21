//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int count;
} Cluster;

// Function prototypes
void generate_random_points(Point points[], int n);
void initialize_clusters(Cluster clusters[], int k);
int assign_points_to_clusters(Point points[], int n, Cluster clusters[], int k);
void update_clusters(Cluster clusters[], int k);
double calculate_distance(Point a, Point b);
void print_clusters(Cluster clusters[], int k);

int main() {
    srand(time(NULL)); // Seed for random generation
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int k = 3; // Number of clusters

    generate_random_points(points, MAX_POINTS);
    initialize_clusters(clusters, k);

    int iterations = 0;
    int assignments;

    do {
        assignments = assign_points_to_clusters(points, MAX_POINTS, clusters, k);
        update_clusters(clusters, k);
        iterations++;
    } while (assignments != 0 && iterations < 100); // Limit to prevent infinite loops

    print_clusters(clusters, k);

    return 0;
}

// Function Definitions

void generate_random_points(Point points[], int n) {
    for (int i = 0; i < n; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }
}

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = rand() % 100;
        clusters[i].centroid.y = rand() % 100;
        clusters[i].count = 0;
    }
}

int assign_points_to_clusters(Point points[], int n, Cluster clusters[], int k) {
    int assignments = 0;

    for (int i = 0; i < k; i++) {
        clusters[i].count = 0; // Reset point count for each cluster
    }
    
    for (int i = 0; i < n; i++) {
        double min_distance = INFINITY;
        int best_cluster = -1;

        for (int j = 0; j < k; j++) {
            double distance = calculate_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                best_cluster = j;
            }
        }

        clusters[best_cluster].points[clusters[best_cluster].count++] = points[i];
        assignments++;
    }

    return assignments;
}

void update_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].count == 0) continue; // Avoid division by zero

        double sum_x = 0, sum_y = 0;
        for (int j = 0; j < clusters[i].count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        clusters[i].centroid.x = sum_x / clusters[i].count;
        clusters[i].centroid.y = sum_y / clusters[i].count;
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void print_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].count; j++) {
            printf(" (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}