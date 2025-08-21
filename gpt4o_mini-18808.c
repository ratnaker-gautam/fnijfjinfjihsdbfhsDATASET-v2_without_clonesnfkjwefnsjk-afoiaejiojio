//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

// Function prototypes
void initialize_clusters(Cluster clusters[], int num_clusters);
double euclidean_distance(Point p1, Point p2);
bool assign_points_to_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points);
void update_centroids(Cluster clusters[], int num_clusters);
void print_clusters(Cluster clusters[], int num_clusters);
void generate_random_points(Point points[], int num_points);

int main() {
    int num_clusters = 3, num_points = 20;
    Cluster clusters[MAX_CLUSTERS];
    Point points[MAX_POINTS];

    generate_random_points(points, num_points);
    initialize_clusters(clusters, num_clusters);

    bool not_converged;
    int iterations = 0;

    do {
        not_converged = assign_points_to_clusters(clusters, num_clusters, points, num_points);
        update_centroids(clusters, num_clusters);
        iterations++;
    } while (not_converged && iterations < 100);

    print_clusters(clusters, num_clusters);
    return 0;
}

void initialize_clusters(Cluster clusters[], int num_clusters) {
    srand(time(NULL));
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid.x = rand() % 100;
        clusters[i].centroid.y = rand() % 100;
        clusters[i].point_count = 0;
    }
}

double euclidean_distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

bool assign_points_to_clusters(Cluster clusters[], int num_clusters, Point points[], int num_points) {
    bool not_converged = false;

    for (int i = 0; i < num_clusters; i++) {
        clusters[i].point_count = 0;
    }

    for (int i = 0; i < num_points; i++) {
        double min_distance = euclidean_distance(points[i], clusters[0].centroid);
        int cluster_index = 0;

        for (int j = 1; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].point_count++] = points[i];
        if (clusters[cluster_index].point_count > 1) {
            not_converged = true;
        }
    }

    return not_converged;
}

void update_centroids(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        if (clusters[i].point_count > 0) {
            double sum_x = 0, sum_y = 0;

            for (int j = 0; j < clusters[i].point_count; j++) {
                sum_x += clusters[i].points[j].x;
                sum_y += clusters[i].points[j].y;
            }

            clusters[i].centroid.x = sum_x / clusters[i].point_count;
            clusters[i].centroid.y = sum_y / clusters[i].point_count;
        }
    }
}

void print_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }
}

void generate_random_points(Point points[], int num_points) {
    srand(time(NULL));
    for (int i = 0; i < num_points; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }
}