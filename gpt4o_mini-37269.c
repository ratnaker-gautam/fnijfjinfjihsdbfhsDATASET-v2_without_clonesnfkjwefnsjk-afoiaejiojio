//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    float x;
    float y;
} Point;

typedef struct {
    float x;
    float y;
    int count; // Number of points assigned to the centroid
} Centroid;

void generateRandomPoints(Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].x = (float)(rand() % 100);
        points[i].y = (float)(rand() % 100);
    }
}

float euclideanDistance(Point a, Centroid b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initializeCentroids(Centroid centroids[], Point points[], int k, int num_points) {
    for (int i = 0; i < k; i++) {
        int random_index = rand() % num_points; // Randomly select centroids from the points
        centroids[i].x = points[random_index].x;
        centroids[i].y = points[random_index].y;
        centroids[i].count = 0; // Initialize count to zero
    }
}

void assignPointsToClusters(Point points[], Centroid centroids[], int cluster_assignments[], int num_points, int k) {
    for (int i = 0; i < num_points; i++) {
        int closest_centroid = 0;
        float min_distance = euclideanDistance(points[i], centroids[0]);
        
        for (int j = 1; j < k; j++) {
            float distance = euclideanDistance(points[i], centroids[j]);
            if (distance < min_distance) {
                min_distance = distance;
                closest_centroid = j;
            }
        }
        cluster_assignments[i] = closest_centroid;
        centroids[closest_centroid].count++; // Increment the count
    }
}

void updateCentroids(Point points[], Centroid centroids[], int cluster_assignments[], int num_points, int k) {
    float new_x[MAX_CLUSTERS] = {0};
    float new_y[MAX_CLUSTERS] = {0};
    int new_count[MAX_CLUSTERS] = {0};

    for (int i = 0; i < num_points; i++) {
        int cluster = cluster_assignments[i];
        new_x[cluster] += points[i].x;
        new_y[cluster] += points[i].y;
        new_count[cluster]++;
    }

    for (int j = 0; j < k; j++) {
        if (new_count[j] != 0) {
            centroids[j].x = new_x[j] / new_count[j];
            centroids[j].y = new_y[j] / new_count[j];
            centroids[j].count = 0; // Reset count for next iteration
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Point points[MAX_POINTS];
    Centroid centroids[MAX_CLUSTERS];
    int cluster_assignments[MAX_POINTS];
    int num_points = 50;
    int k = 3; // Number of clusters

    generateRandomPoints(points, num_points);
    initializeCentroids(centroids, points, k, num_points);

    // K-Means algorithm
    for (int iteration = 0; iteration < 10; iteration++) {
        assignPointsToClusters(points, centroids, cluster_assignments, num_points, k);
        updateCentroids(points, centroids, cluster_assignments, num_points, k);
    }

    // Print the final centroids
    printf("Final Centroids:\n");
    for (int i = 0; i < k; i++) {
        printf("Centroid %d: (%.2f, %.2f)\n", i, centroids[i].x, centroids[i].y);
    }

    return 0;
}