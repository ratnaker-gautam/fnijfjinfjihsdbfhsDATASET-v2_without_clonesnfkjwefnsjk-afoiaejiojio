//Falcon-180B DATASET v1.0 Category: Data mining ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to calculate Euclidean distance between two points
double euclidean_distance(double *point1, double *point2, int num_dimensions) {
    double distance = 0.0;
    for (int i = 0; i < num_dimensions; i++) {
        distance += pow(point1[i] - point2[i], 2.0);
    }
    return sqrt(distance);
}

// Function to find k nearest neighbors using brute force method
void find_k_nearest_neighbors(double **data_set, int num_data_points, int num_dimensions, int k, double *query_point, int *neighbor_indices, double *distances) {
    for (int i = 0; i < num_data_points; i++) {
        double distance = euclidean_distance(query_point, data_set[i], num_dimensions);
        if (distances[k - 1] > distance || k == 1) {
            for (int j = k - 1; j >= 1; j--) {
                distances[j] = distances[j - 1];
                neighbor_indices[j] = neighbor_indices[j - 1];
            }
            distances[0] = distance;
            neighbor_indices[0] = i;
        }
    }
}

int main() {
    // Example data set with 5 data points in 2D space
    double data_set[5][2] = {{1.0, 2.0}, {2.0, 3.0}, {3.0, 4.0}, {4.0, 5.0}, {5.0, 6.0}};
    int num_data_points = 5;
    int num_dimensions = 2;

    // Example query point
    double query_point[2] = {3.0, 4.0};

    // Find 3 nearest neighbors of the query point
    int k = 3;
    int neighbor_indices[k];
    double distances[k];
    find_k_nearest_neighbors(data_set, num_data_points, num_dimensions, k, query_point, neighbor_indices, distances);

    // Print results
    printf("k nearest neighbors of query point (%lf, %lf):\n", query_point[0], query_point[1]);
    for (int i = 0; i < k; i++) {
        printf("Neighbor %d: (%lf, %lf) with distance %lf\n", i + 1, data_set[neighbor_indices[i]][0], data_set[neighbor_indices[i]][1], distances[i]);
    }

    return 0;
}