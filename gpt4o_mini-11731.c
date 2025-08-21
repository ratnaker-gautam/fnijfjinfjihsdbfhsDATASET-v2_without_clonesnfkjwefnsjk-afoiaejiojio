//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int points_count;
} Cluster;

void initialize_clusters(Cluster clusters[], int k) {
    // Randomly initialize cluster centroids
    for(int i = 0; i < k; i++) {
        clusters[i].centroid.x = (double)(rand() % 100);
        clusters[i].centroid.y = (double)(rand() % 100);
        clusters[i].points_count = 0;
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int assign_to_nearest_cluster(Point point, Cluster clusters[], int k) {
    double min_distance = calculate_distance(point, clusters[0].centroid);
    int cluster_index = 0;

    for(int i = 1; i < k; i++) {
        double distance = calculate_distance(point, clusters[i].centroid);
        if(distance < min_distance) {
            min_distance = distance;
            cluster_index = i;
        }
    }
    return cluster_index;
}

void calculate_centroids(Cluster clusters[], int k) {
    for(int i = 0; i < k; i++) {
        if(clusters[i].points_count == 0) continue;
        clusters[i].centroid.x = 0;
        clusters[i].centroid.y = 0;

        for(int j = 0; j < clusters[i].points_count; j++) {
            clusters[i].centroid.x += clusters[i].points[j].x;
            clusters[i].centroid.y += clusters[i].points[j].y;
        }
        clusters[i].centroid.x /= clusters[i].points_count;
        clusters[i].centroid.y /= clusters[i].points_count;
    }
}

void clear_clusters(Cluster clusters[], int k) {
    for(int i = 0; i < k; i++) {
        clusters[i].points_count = 0;
    }
}

int main() {
    int num_points, k;

    printf("Enter the number of points to cluster (max %d): ", MAX_POINTS);
    scanf("%d", &num_points);
    if(num_points > MAX_POINTS) {
        printf("Exceeds maximum points limit!\n");
        return 1;
    }

    Point points[MAX_POINTS];
    printf("Enter the points (x y):\n");
    for(int i = 0; i < num_points; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);
    if(k > MAX_CLUSTERS || k <= 0) {
        printf("Invalid number of clusters!\n");
        return 1;
    }

    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k);
    
    int iterations = 0;
    int cluster_changes;
    do {
        iterations++;
        cluster_changes = 0;

        clear_clusters(clusters, k);

        // Assign points to the nearest cluster
        for(int i = 0; i < num_points; i++) {
            int cluster_index = assign_to_nearest_cluster(points[i], clusters, k);
            clusters[cluster_index].points[clusters[cluster_index].points_count++] = points[i];
        }

        // Save previous centroids for change detection
        Point previous_centroids[MAX_CLUSTERS];
        for(int i = 0; i < k; i++) {
            previous_centroids[i] = clusters[i].centroid;
        }

        calculate_centroids(clusters, k);

        // Check for changes in cluster centroids
        for(int i = 0; i < k; i++) {
            if(calculate_distance(previous_centroids[i], clusters[i].centroid) > 0.0001) {
                cluster_changes++;
            }
        }
    } while(cluster_changes > 0);

    // Output the results
    printf("\nClustering Results after %d iterations:\n", iterations);
    for(int i = 0; i < k; i++) {
        printf("Cluster %d Centroid: (%.2f, %.2f) - Points:\n", i+1, clusters[i].centroid.x, clusters[i].centroid.y);
        for(int j = 0; j < clusters[i].points_count; j++) {
            printf("\t(%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }

    return 0;
}