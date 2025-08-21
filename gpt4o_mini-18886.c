//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define THRESHOLD 0.001

typedef struct {
    double coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

void initialize_points(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].coordinates[0] = rand() % 100;  // Random x-coordinate
        points[i].coordinates[1] = rand() % 100;  // Random y-coordinate
    }
}

void print_points(Point points[], int num_points) {
    printf("Points:\n");
    for (int i = 0; i < num_points; i++) {
        printf("(%f, %f)\n", points[i].coordinates[0], points[i].coordinates[1]);
    }
}

void print_clusters(Cluster clusters[], int num_clusters) {
    printf("Clusters:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Centroid (%f, %f)\n", i, 
               clusters[i].centroid.coordinates[0], 
               clusters[i].centroid.coordinates[1]);
        printf("Points in Cluster %d:\n", i);
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("\t(%f, %f)\n", clusters[i].points[j].coordinates[0], 
                                 clusters[i].points[j].coordinates[1]);
        }
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.coordinates[0] - b.coordinates[0], 2) +
                pow(a.coordinates[1] - b.coordinates[1], 2));
}

void compute_centroid(Cluster* cluster) {
    double sum_x = 0, sum_y = 0;
    for (int i = 0; i < cluster->point_count; i++) {
        sum_x += cluster->points[i].coordinates[0];
        sum_y += cluster->points[i].coordinates[1];
    }
    cluster->centroid.coordinates[0] = sum_x / cluster->point_count;
    cluster->centroid.coordinates[1] = sum_y / cluster->point_count;
}

int assign_clusters(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    int changes = 0;

    for (int i = 0; i < num_points; i++) {
        int closest_cluster = 0;
        double min_distance = distance(points[i], clusters[0].centroid);
        for (int j = 1; j < num_clusters; j++) {
            double current_distance = distance(points[i], clusters[j].centroid);
            if (current_distance < min_distance) {
                min_distance = current_distance;
                closest_cluster = j;
            }
        }
        if (clusters[closest_cluster].point_count < MAX_POINTS) {
            clusters[closest_cluster].points[clusters[closest_cluster].point_count++] = points[i];
        }
        changes += clusters[closest_cluster].point_count ? 1 : 0;
    }
    
    return changes;
}

void clear_clusters(Cluster clusters[], int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].point_count = 0;
    }
}

void kmeans(Point points[], int num_points, Cluster clusters[], int num_clusters) {
    int iterations = 0;
    int changes;
    
    do {
        clear_clusters(clusters, num_clusters);
        changes = assign_clusters(points, num_points, clusters, num_clusters);
        
        // Recompute centroids for each cluster
        for (int i = 0; i < num_clusters; i++) {
            compute_centroid(&clusters[i]);
        }
        
        iterations++;
    } while (changes > 0 && iterations < 100); // Max 100 iterations for safety
}

int main() {
    srand(time(0));

    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int num_points = 20;     // Number of points
    int num_clusters = 3;    // Number of clusters

    initialize_points(points, num_points);
    print_points(points, num_points);

    // Initialize clusters with random points
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].centroid = points[rand() % num_points];
        clusters[i].point_count = 0;
    }

    kmeans(points, num_points, clusters, num_clusters);
    print_clusters(clusters, num_clusters);

    return 0;
}