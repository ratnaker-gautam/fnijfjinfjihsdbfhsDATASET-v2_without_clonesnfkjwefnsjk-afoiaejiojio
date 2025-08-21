//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2
#define EPSILON 1e-4

typedef struct {
    double coordinates[DIMENSIONS];
    int cluster_id;
} Point;

typedef struct {
    double centroid[DIMENSIONS];
    int n_points;
} Cluster;

void generate_random_points(Point points[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].coordinates[j] = (double)(rand() % 100);
        }
        points[i].cluster_id = -1; // initialize with no cluster
    }
}

double calculate_distance(Point *point, double centroid[]) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += pow(point->coordinates[i] - centroid[i], 2);
    }
    return sqrt(sum);
}

void initialize_clusters(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid[j] = (double)(rand() % 100);
        }
        clusters[i].n_points = 0; // initialize with zero points
    }
}

int assign_points_to_clusters(Point points[], Cluster clusters[], int n_points, int k) {
    int changes = 0;
    for (int i = 0; i < n_points; i++) {
        int closest_cluster = -1;
        double min_distance = INFINITY;

        for (int j = 0; j < k; j++) {
            double distance = calculate_distance(&points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }

        if (points[i].cluster_id != closest_cluster) {
            points[i].cluster_id = closest_cluster;
            changes++;
        }
    }
    return changes;
}

void update_centroids(Point points[], Cluster clusters[], int n_points, int k) {
    for (int j = 0; j < k; j++) {
        for (int d = 0; d < DIMENSIONS; d++) {
            clusters[j].centroid[d] = 0.0; // reset centroid
        }
        clusters[j].n_points = 0; // reset number of points

        for (int i = 0; i < n_points; i++) {
            if (points[i].cluster_id == j) {
                clusters[j].n_points++;
                for (int d = 0; d < DIMENSIONS; d++) {
                    clusters[j].centroid[d] += points[i].coordinates[d];
                }
            }
        }
        if (clusters[j].n_points > 0) {
            for (int d = 0; d < DIMENSIONS; d++) {
                clusters[j].centroid[d] /= clusters[j].n_points; // mean of points
            }
        }
    }
}

void print_results(Point points[], int n_points) {
    for (int i = 0; i < n_points; i++) {
        printf("Point %d: [%f, %f] is in cluster %d\n", i, points[i].coordinates[0], points[i].coordinates[1], points[i].cluster_id);
    }
}

int main() {
    srand(time(NULL));

    int n_points = MAX_POINTS;
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int k = 3; // number of clusters

    generate_random_points(points, n_points);
    initialize_clusters(clusters, k);

    int changes;
    do {
        changes = assign_points_to_clusters(points, clusters, n_points, k);
        update_centroids(points, clusters, n_points, k);
    } while (changes > 0);

    print_results(points, n_points);

    return 0;
}