//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a data point
typedef struct {
    double x;
    double y;
} Point;

// Function to calculate the Euclidean distance between two points
double euclideanDistance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Function to perform clustering using the K-means algorithm
void kMeansClustering(Point *points, int n, int k) {
    Point centroids[k];
    // Initialize centroids to random points
    for (int i = 0; i < k; i++) {
        centroids[i] = points[rand() % n];
    }

    int clusterAssignments[n];
    int changed = 1;

    while (changed) {
        changed = 0;

        // Assignment step: assign points to the nearest centroid
        for (int i = 0; i < n; i++) {
            int bestCluster = 0;
            double bestDistance = euclideanDistance(points[i], centroids[0]);

            for (int j = 1; j < k; j++) {
                double distance = euclideanDistance(points[i], centroids[j]);
                if (distance < bestDistance) {
                    bestDistance = distance;
                    bestCluster = j;
                }
            }
            if (clusterAssignments[i] != bestCluster) {
                clusterAssignments[i] = bestCluster;
                changed = 1; // A point changed its cluster
            }
        }

        // Update step: recalculate the centroids
        for (int i = 0; i < k; i++) {
            double sumX = 0, sumY = 0;
            int count = 0;

            for (int j = 0; j < n; j++) {
                if (clusterAssignments[j] == i) {
                    sumX += points[j].x;
                    sumY += points[j].y;
                    count++;
                }
            }
            if (count > 0) {
                centroids[i].x = sumX / count;
                centroids[i].y = sumY / count;
            }
        }
    }

    // Print the results
    for (int i = 0; i < n; i++) {
        printf("Point (%.2f, %.2f) is in cluster %d\n", points[i].x, points[i].y, clusterAssignments[i]);
    }
}

int main() {
    int n, k;

    // Get the number of points and clusters from the user
    printf("Enter the number of data points: ");
    scanf("%d", &n);
    printf("Enter the number of clusters: ");
    scanf("%d", &k);

    // Dynamically allocate memory for points
    Point *points = (Point *)malloc(n * sizeof(Point));
    if (points == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    // Input points from the user
    for (int i = 0; i < n; i++) {
        printf("Enter coordinates for point %d (x y): ", i + 1);
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    // Perform K-means clustering
    kMeansClustering(points, n, k);

    // Free allocated memory
    free(points);
    
    return 0;
}