//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Our data points, each with a dreamy pastel hue
typedef struct Point {
    float x, y;
} Point;

// Let's store our clustered points in colorful categories
typedef struct Cluster {
    Point* points;
    int size, capacity;
    int color;
} Cluster;

// Our cheerful clustering algorithm
void cluster(Point* points, int num_points, int num_clusters) {
    // Scatter our points like confetti
    Cluster* clusters = malloc(sizeof(Cluster) * num_clusters);
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].size = 0;
        clusters[i].capacity = 10;
        clusters[i].points = malloc(sizeof(Point) * 10);
        clusters[i].color = rand() % 256;
    }

    // Dance with our data points
    for (int i = 0; i < num_points; i++) {
        // Find the nearest cluster
        float min_distance = INFINITY;
        int min_cluster = 0;
        for (int j = 0; j < num_clusters; j++) {
            float distance = sqrt(pow(points[i].x - clusters[j].points[0].x, 2) + 
                                  pow(points[i].y - clusters[j].points[0].y, 2));
            if (distance < min_distance) {
                min_distance = distance;
                min_cluster = j;
            }
        }

        // Add the point to the cluster
        if (clusters[min_cluster].size == clusters[min_cluster].capacity) {
            clusters[min_cluster].capacity *= 2;
            clusters[min_cluster].points = realloc(clusters[min_cluster].points, sizeof(Point) * clusters[min_cluster].capacity);
        }
        clusters[min_cluster].points[clusters[min_cluster].size++] = points[i];
    }

    // Present our vibrant clusters
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d (color: %d):\n", i, clusters[i].color);
        for (int j = 0; j < clusters[i].size; j++) {
            printf("(%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("\n");
    }

    // Free our memory, we don't want any stray rainbows
    for (int i = 0; i < num_clusters; i++) {
        free(clusters[i].points);
    }
    free(clusters);
}

int main() {
    // Gather our data points
    int num_points;
    printf("How many data points do you have in your rainbow? ");
    scanf("%d", &num_points);
    Point* points = malloc(sizeof(Point) * num_points);
    for (int i = 0; i < num_points; i++) {
        printf("Enter the coordinates of point %d (x, y): ", i);
        scanf("%f %f", &points[i].x, &points[i].y);
    }

    // Choose the number of clusters
    int num_clusters;
    printf("How many clusters do you want to paint your data with? ");
    scanf("%d", &num_clusters);

    // Let the clustering magic begin!
    cluster(points, num_points, num_clusters);

    // Clean up our rainbow
    free(points);
    return 0;
}