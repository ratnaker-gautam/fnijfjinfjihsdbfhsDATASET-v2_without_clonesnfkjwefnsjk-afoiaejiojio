//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 10000

// Structure to represent a data point
typedef struct {
    double x;
    double y;
} point_t;

// Function to calculate the distance between two points
double distance(point_t p1, point_t p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

// Function to calculate the k-nearest neighbors of a point
void k_nn(point_t *points, int k, point_t *result) {
    int i, j;
    double min_distance = INFINITY;
    for (i = 0; i < N; i++) {
        for (j = i + 1; j < N; j++) {
            if (distance(points[i], points[j]) < min_distance) {
                min_distance = distance(points[i], points[j]);
                result[0] = points[i];
                result[1] = points[j];
            }
        }
    }
}

int main() {
    point_t points[N];
    for (int i = 0; i < N; i++) {
        points[i].x = (double)i / 10.0;
        points[i].y = (double)(i % 2) * 2.0 - 1.0;
    }

    // Calculate the k-nearest neighbors of the point (5, 3)
    point_t k_nn_points[3];
    k_nn(points, 3, k_nn_points);

    // Print the k-nearest neighbors
    for (int i = 0; i < 3; i++) {
        printf("%.2f,%.2f\n", k_nn_points[i].x, k_nn_points[i].y);
    }

    return 0;
}