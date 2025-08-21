//Code Llama-13B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: curious
// Unique C Clustering Algorithm Implementation Example Program

#include <stdio.h>
#include <stdlib.h>

// Define the number of clusters and the number of data points
#define K 3
#define N 10

// Define the data points and their corresponding labels
int data[N][2] = {
    {1, 2},
    {3, 4},
    {5, 6},
    {7, 8},
    {9, 10},
    {11, 12},
    {13, 14},
    {15, 16},
    {17, 18},
    {19, 20}
};

int labels[N] = {
    0,
    0,
    1,
    1,
    1,
    2,
    2,
    2,
    0,
    0
};

// Define the centroids and their corresponding labels
int centroids[K][2] = {
    {0, 0},
    {0, 0},
    {0, 0}
};

int centroid_labels[K] = {
    0,
    0,
    0
};

// Define the function to calculate the distance between two points
double distance(int x1, int y1, int x2, int y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

// Define the function to calculate the centroid of a cluster
void calculate_centroid(int cluster_index, int cluster_size, int cluster_labels[], int centroid[]) {
    int sum_x = 0;
    int sum_y = 0;

    for (int i = 0; i < cluster_size; i++) {
        int point_index = cluster_labels[i];
        sum_x += data[point_index][0];
        sum_y += data[point_index][1];
    }

    centroid[0] = sum_x / cluster_size;
    centroid[1] = sum_y / cluster_size;
}

// Define the function to update the centroids of a cluster
void update_centroids(int cluster_index, int cluster_size, int cluster_labels[], int centroid[]) {
    int old_centroid[2];
    old_centroid[0] = centroids[cluster_index][0];
    old_centroid[1] = centroids[cluster_index][1];

    calculate_centroid(cluster_index, cluster_size, cluster_labels, centroid);

    if (centroid[0] != old_centroid[0] || centroid[1] != old_centroid[1]) {
        centroids[cluster_index][0] = centroid[0];
        centroids[cluster_index][1] = centroid[1];
    }
}

// Define the function to update the labels of a cluster
void update_labels(int cluster_index, int cluster_size, int cluster_labels[], int centroid[]) {
    for (int i = 0; i < cluster_size; i++) {
        int point_index = cluster_labels[i];
        double distance_to_centroid = distance(data[point_index][0], data[point_index][1], centroid[0], centroid[1]);

        if (distance_to_centroid < 0.5) {
            labels[point_index] = cluster_index;
        }
    }
}

// Define the main function
int main() {
    // Initialize the centroids and labels
    for (int i = 0; i < K; i++) {
        centroids[i][0] = data[i][0];
        centroids[i][1] = data[i][1];
        centroid_labels[i] = i;
    }

    // Iterate until convergence
    for (int i = 0; i < 100; i++) {
        // Update the centroids and labels
        for (int j = 0; j < K; j++) {
            int cluster_size = 0;
            int cluster_labels[N];

            for (int k = 0; k < N; k++) {
                if (labels[k] == j) {
                    cluster_labels[cluster_size++] = k;
                }
            }

            int centroid[2];
            calculate_centroid(j, cluster_size, cluster_labels, centroid);
            update_centroids(j, cluster_size, cluster_labels, centroid);
            update_labels(j, cluster_size, cluster_labels, centroid);
        }
    }

    // Print the final labels and centroids
    for (int i = 0; i < N; i++) {
        printf("Label of point %d: %d\n", i, labels[i]);
    }

    for (int i = 0; i < K; i++) {
        printf("Centroid of cluster %d: (%d, %d)\n", i, centroids[i][0], centroids[i][1]);
    }

    return 0;
}