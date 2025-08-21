//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate Euclidean Distance
double euclideanDistance(double* point1, double* point2, int num_dimensions) {
    double distance = 0;
    for (int i = 0; i < num_dimensions; i++) {
        distance += pow(point1[i] - point2[i], 2);
    }
    return sqrt(distance);
}

// Function to perform k-means clustering
void kmeansClustering(double* data, int num_points, int k, double* centroids, int num_dimensions) {
    int num_clusters = k;
    int num_points_per_cluster = 0;
    int cluster_count = 0;
    int data_size = num_points * num_dimensions;

    // Initialize centroids randomly
    for (int i = 0; i < k; i++) {
        double sum = 0;
        for (int j = 0; j < num_dimensions; j++) {
            sum += data[j * num_points + i];
        }
        centroids[i] = sum / num_points;
    }

    // Assign data points to clusters
    while (num_points_per_cluster < num_points) {
        cluster_count++;
        for (int i = 0; i < num_points; i++) {
            double min_distance = euclideanDistance(data + i * num_dimensions, centroids, num_dimensions);
            int min_cluster = 0;
            for (int j = 1; j < k; j++) {
                double distance = euclideanDistance(data + i * num_dimensions, centroids + j * num_dimensions, num_dimensions);
                if (min_distance > distance) {
                    min_cluster = j;
                    min_distance = distance;
                }
            }
            data[i * num_dimensions + cluster_count * num_dimensions] = min_cluster;
            num_points_per_cluster++;
        }
    }

    // Print the clusters
    for (int i = 0; i < num_points; i++) {
        printf("Point %d belongs to cluster %d\n", i + 1, data[i * num_dimensions + cluster_count * num_dimensions] + 1);
    }
}

int main() {
    int num_points = 100;
    int num_dimensions = 2;
    int k = 3;
    double data[num_points * num_dimensions];

    // Generate random data points
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < num_dimensions; j++) {
            data[i * num_dimensions + j] = rand() % 100;
        }
    }

    // Perform k-means clustering
    double centroids[k * num_dimensions];
    kmeansClustering(data, num_points, k, centroids, num_dimensions);

    return 0;
}