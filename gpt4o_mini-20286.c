//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int count;
    Point points[MAX_DATA_POINTS];
} Cluster;

typedef struct {
    int k;
    Cluster clusters[MAX_CLUSTERS];
} KMeans;

void paranoid_memory_check(void *ptr) {
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed. I can't trust this process!\n");
        exit(EXIT_FAILURE);
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initialize_clusters(KMeans *kmeans, int k) {
    kmeans->k = k;
    for (int i = 0; i < k; i++) {
        kmeans->clusters[i].centroid.x = (rand() % 100) + 1; // Random x
        kmeans->clusters[i].centroid.y = (rand() % 100) + 1; // Random y
        kmeans->clusters[i].count = 0;
    }
}

void assign_points_to_clusters(KMeans *kmeans, Point *data, int num_points) {
    for (int i = 0; i < kmeans->k; i++) {
        kmeans->clusters[i].count = 0; // Reset count
    }
    
    for (int i = 0; i < num_points; i++) {
        double min_dist = INFINITY;
        int closest_cluster = -1;
        
        for (int j = 0; j < kmeans->k; j++) {
            double dist = distance(data[i], kmeans->clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                closest_cluster = j;
            }
        }

        // Push point into the closest cluster
        if (closest_cluster != -1) {
            if (kmeans->clusters[closest_cluster].count < MAX_DATA_POINTS) {
                kmeans->clusters[closest_cluster].points[kmeans->clusters[closest_cluster].count++] = data[i];
            } else {
                fprintf(stderr, "Cluster %d is already at maximum capacity! Can I really trust this data?\n", closest_cluster);
            }
        }
    }
}

void calculate_centroids(KMeans *kmeans) {
    for (int i = 0; i < kmeans->k; i++) {
        if (kmeans->clusters[i].count > 0) {
            double sum_x = 0, sum_y = 0;
            for (int j = 0; j < kmeans->clusters[i].count; j++) {
                sum_x += kmeans->clusters[i].points[j].x;
                sum_y += kmeans->clusters[i].points[j].y;
            }
            kmeans->clusters[i].centroid.x = sum_x / kmeans->clusters[i].count;
            kmeans->clusters[i].centroid.y = sum_y / kmeans->clusters[i].count;
        }
    }
}

int main() {
    srand(time(NULL));

    int num_points = 20; // Example: we want to cluster 20 points
    Point *data = (Point *)malloc(num_points * sizeof(Point));
    paranoid_memory_check(data);
    
    // Generating random data points
    for (int i = 0; i < num_points; i++) {
        data[i].x = rand() % 100;
        data[i].y = rand() % 100;
    }

    int k;
    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    if (scanf("%d", &k) != 1 || k <= 0 || k > MAX_CLUSTERS) {
        fprintf(stderr, "Invalid cluster size! Trust no one!\n");
        free(data);
        exit(EXIT_FAILURE);
    }

    KMeans kmeans;
    initialize_clusters(&kmeans, k);

    for (int iterations = 0; iterations < 10; iterations++) { // 10 iterations
        assign_points_to_clusters(&kmeans, data, num_points);
        calculate_centroids(&kmeans);

        printf("Iteration %d:\n", iterations + 1);
        for (int i = 0; i < kmeans.k; i++) {
            printf("Cluster %d centroid: (%.2f, %.2f) with %d points\n", i + 1, kmeans.clusters[i].centroid.x, kmeans.clusters[i].centroid.y, kmeans.clusters[i].count);
        }
        printf("\n");
    }

    free(data);
    return 0;
}