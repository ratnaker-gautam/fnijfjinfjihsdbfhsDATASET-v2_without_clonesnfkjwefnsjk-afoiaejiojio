//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100000
#define R 6371   // Earth's radius in kilometers

typedef struct {
    double lat;
    double lon;
} Point;

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Generate random points
    Point points[N];
    for (int i = 0; i < N; i++) {
        points[i].lat = (rand() / (double)RAND_MAX) * 180.0 - 90.0;
        points[i].lon = (rand() / (double)RAND_MAX) * 360.0 - 180.0;
    }

    // Compute distances between points
    double distances[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            distances[i][j] = acos(sin(points[i].lat) * sin(points[j].lat) + cos(points[i].lat) * cos(points[j].lat) * cos(points[i].lon - points[j].lon)) * R;
        }
    }

    // Compute mean and standard deviation of distances
    double mean = 0.0;
    double stddev = 0.0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            mean += distances[i][j];
        }
    }
    mean /= (N * N);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            stddev += pow(distances[i][j] - mean, 2);
        }
    }
    stddev /= (N * N);
    stddev = sqrt(stddev);

    // Print results
    printf("Mean distance: %.2f km\n", mean);
    printf("Standard deviation of distance: %.2f km\n", stddev);

    return 0;
}