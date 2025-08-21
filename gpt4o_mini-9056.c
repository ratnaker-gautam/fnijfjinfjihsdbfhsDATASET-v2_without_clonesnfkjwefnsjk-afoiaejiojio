//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000
#define MAX_CLUSTERS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int num_points;
    Point *points;
} Cluster;

void calculate_centroids(Cluster *clusters, int k);
double euclidean_distance(Point a, Point b);
int assign_points_to_clusters(Point *points, int num_points, Cluster *clusters, int k);
void free_clusters(Cluster *clusters, int k);
void print_clusters(Cluster *clusters, int k);
void k_means(Point *points, int num_points, int k);

int main() {
    int num_points, k;
    Point *points = malloc(MAX_POINTS * sizeof(Point));

    printf("Enter the number of points (max %d): ", MAX_POINTS);
    scanf("%d", &num_points);
    if (num_points > MAX_POINTS) {
        printf("Exceeded maximum number of points.\n");
        free(points);
        return 1;
    }

    printf("Enter the points (x y format):\n");
    for (int i = 0; i < num_points; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    printf("Enter the number of clusters (k): ");
    scanf("%d", &k);
    if (k > MAX_CLUSTERS) {
        printf("Exceeded maximum number of clusters.\n");
        free(points);
        return 1;
    }

    k_means(points, num_points, k);

    free(points);
    return 0;
}

void k_means(Point *points, int num_points, int k) {
    Cluster *clusters = malloc(k * sizeof(Cluster));
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[i];
        clusters[i].num_points = 0;
        clusters[i].points = malloc(num_points * sizeof(Point));
    }

    int changed;
    do {
        changed = assign_points_to_clusters(points, num_points, clusters, k);
        calculate_centroids(clusters, k);
    } while (changed > 0);

    print_clusters(clusters, k);
    free_clusters(clusters, k);
    free(clusters);
}

int assign_points_to_clusters(Point *points, int num_points, Cluster *clusters, int k) {
    int changed = 0;
    for (int i = 0; i < k; i++) {
        clusters[i].num_points = 0; // Reset the cluster points count
    }

    for (int i = 0; i < num_points; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(points[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].num_points++] = points[i];
        changed++;
    }
    return changed;
}

void calculate_centroids(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0.0, sum_y = 0.0;
        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        if (clusters[i].num_points > 0) {
            clusters[i].centroid.x = sum_x / clusters[i].num_points;
            clusters[i].centroid.y = sum_y / clusters[i].num_points;
        }
    }
}

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void print_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}

void free_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        free(clusters[i].points);
    }
}