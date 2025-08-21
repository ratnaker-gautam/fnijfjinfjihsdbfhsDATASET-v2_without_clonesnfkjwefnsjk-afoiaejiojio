//Gemma-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: complex
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define MAX_POINTS 100
#define DIM 3

typedef struct point {
    double x;
    double y;
    double z;
} point;

int main() {

    point points[MAX_POINTS];
    int i, j, k, cluster_num = 0;
    double distance, min_distance = 1000, centroid[DIM];

    // Generate points
    for (i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() % 10;
        points[i].y = rand() % 10;
        points[i].z = rand() % 10;
    }

    // Calculate distances
    for (i = 0; i < MAX_POINTS; i++) {
        for (j = 0; j < MAX_POINTS; j++) {
            if (i != j) {
                distance = sqrt(pow(points[i].x - points[j].x, 2) + pow(points[i].y - points[j].y, 2) + pow(points[i].z - points[j].z, 2));
                if (distance < min_distance) {
                    min_distance = distance;
                }
            }
        }
    }

    // Find the centroid
    for (k = 0; k < DIM; k++) {
        centroid[k] = 0;
        for (i = 0; i < MAX_POINTS; i++) {
            centroid[k] += points[i].x;
            centroid[k] += points[i].y;
            centroid[k] += points[i].z;
        }
        centroid[k] /= MAX_POINTS;
    }

    // Assign points to clusters
    for (i = 0; i < MAX_POINTS; i++) {
        distance = sqrt(pow(points[i].x - centroid[0], 2) + pow(points[i].y - centroid[1], 2) + pow(points[i].z - centroid[2], 2));
        if (distance < min_distance) {
            cluster_num++;
        }
    }

    // Print cluster num
    printf("Number of clusters: %d", cluster_num);

    return 0;
}