//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000

typedef struct Point {
    double x;
    double y;
    double z;
} Point;

int main() {
    Point points[MAX_POINTS];
    int i;
    double x, y, z;

    // Generate points
    for (i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() % 1000;
        points[i].y = rand() % 1000;
        points[i].z = rand() % 1000;
    }

    // Get user input
    printf("Enter x: ");
    scanf("%lf", &x);
    printf("Enter y: ");
    scanf("%lf", &y);
    printf("Enter z: ");
    scanf("%lf", &z);

    // Find nearest point
    int nearestPointIndex = -1;
    double minDistance = MAX_POINTS;
    for (i = 0; i < MAX_POINTS; i++) {
        double distance = sqrt(pow(points[i].x - x, 2) + pow(points[i].y - y, 2) + pow(points[i].z - z, 2));
        if (distance < minDistance) {
            minDistance = distance;
            nearestPointIndex = i;
        }
    }

    // Print nearest point
    if (nearestPointIndex != -1) {
        printf("Nearest point: (%lf, %lf, %lf)\n", points[nearestPointIndex].x, points[nearestPointIndex].y, points[nearestPointIndex].z);
    } else {
        printf("No nearest point found.\n");
    }

    return 0;
}