//Code Llama-13B DATASET v1.0 Category: Data mining ; Style: Donald Knuth
/*
 *  Donald Knuth style data mining program
 *  in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

// Struct to represent a data point
typedef struct {
    int x;
    int y;
} DataPoint;

// Function to calculate the distance between two data points
double distance(DataPoint p1, DataPoint p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

// Function to find the nearest neighbor
DataPoint nearestNeighbor(DataPoint p, DataPoint* dataset, int n) {
    DataPoint nearest = dataset[0];
    double minDist = distance(p, nearest);

    for (int i = 1; i < n; i++) {
        DataPoint current = dataset[i];
        double dist = distance(p, current);

        if (dist < minDist) {
            minDist = dist;
            nearest = current;
        }
    }

    return nearest;
}

// Main function
int main() {
    // Initialize the dataset
    DataPoint dataset[] = {
        {1, 2}, {3, 4}, {5, 6}, {7, 8}, {9, 10}
    };

    // Initialize the query point
    DataPoint query = {11, 12};

    // Find the nearest neighbor
    DataPoint nearest = nearestNeighbor(query, dataset, 5);

    // Print the nearest neighbor
    printf("Nearest neighbor: (%d, %d)\n", nearest.x, nearest.y);

    return 0;
}