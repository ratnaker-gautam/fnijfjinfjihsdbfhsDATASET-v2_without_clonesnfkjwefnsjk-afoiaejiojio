//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 10000000
#define PI 3.14159265358979323846

// Function to calculate the distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2-x1,2)+pow(y2-y1,2));
}

int main() {
    double x1, y1, x2, y2;
    int i, j;
    double min_dist = 1000000.0;
    double avg_dist = 0.0;
    clock_t start, end;
    double cpu_time_used;

    // Generate random points
    for(i=0; i<N; i++) {
        x1 = rand()%1000;
        y1 = rand()%1000;
        x2 = rand()%1000;
        y2 = rand()%1000;

        // Calculate distance between points
        double dist = distance(x1, y1, x2, y2);

        // Update minimum distance
        if(dist < min_dist) {
            min_dist = dist;
        }

        // Update average distance
        avg_dist += dist;
    }

    // Print results
    avg_dist /= N;
    printf("Minimum distance between points: %.2f\n", min_dist);
    printf("Average distance between points: %.2f\n", avg_dist);

    // Measure CPU time used
    start = clock();
    for(j=0; j<1000000; j++) {
        distance(0,0,0,0);
    }
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    printf("CPU time used: %.2f seconds\n", cpu_time_used);

    return 0;
}