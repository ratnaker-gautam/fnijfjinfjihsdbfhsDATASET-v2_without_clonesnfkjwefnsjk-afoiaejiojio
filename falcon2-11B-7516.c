//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Set random seed for reproducibility
    srand(time(0));

    // Define the number of clusters and data points
    int num_clusters = 3;
    int num_data = 100;

    // Generate random data points
    double data[num_data][2];
    for (int i = 0; i < num_data; i++) {
        data[i][0] = rand() % 10 - 5;
        data[i][1] = rand() % 10 - 5;
    }

    // Initialize cluster centroids
    double centroids[num_clusters][2];
    for (int i = 0; i < num_clusters; i++) {
        centroids[i][0] = rand() % 10 - 5;
        centroids[i][1] = rand() % 10 - 5;
    }

    // Perform K-Means clustering
    int assignments[num_data];
    for (int i = 0; i < num_data; i++) {
        double min_dist = 1000;
        int min_cluster = -1;
        for (int j = 0; j < num_clusters; j++) {
            double dist = 0;
            for (int k = 0; k < 2; k++) {
                dist += (data[i][k] - centroids[j][k]) * (data[i][k] - centroids[j][k]);
            }
            if (dist < min_dist) {
                min_dist = dist;
                min_cluster = j;
            }
        }
        assignments[i] = min_cluster;
    }

    // Print results
    printf("Assignments:\n");
    for (int i = 0; i < num_data; i++) {
        printf("%d ", assignments[i]);
    }
    printf("\n");

    printf("Centroids:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("(%f, %f)\n", centroids[i][0], centroids[i][1]);
    }

    return 0;
}