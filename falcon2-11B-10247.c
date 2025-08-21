//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define constants
#define MAX_ITERATIONS 100
#define MAX_POINT_DISTANCE 1000
#define MAX_DISTANCE_FROM_ORIGIN 2000

// Function to generate a random point within a given range
float generateRandomPoint(float minX, float maxX, float minY, float maxY) {
    float x = (float)rand() / RAND_MAX * (maxX - minX) + minX;
    float y = (float)rand() / RAND_MAX * (maxY - minY) + minY;
    return sqrt(x * x + y * y);
}

// Function to generate a fractal
void generateFractal() {
    int i;
    float x, y;
    float distance = 0;
    float pointDistance = generateRandomPoint(0, MAX_DISTANCE_FROM_ORIGIN, 0, MAX_DISTANCE_FROM_ORIGIN);

    // Draw the first point
    printf("Point (%.2f, %.2f)\n", x, y);

    // Iterate through the iterations
    for (i = 0; i < MAX_ITERATIONS; i++) {
        // Generate a random point within the point distance
        x = generateRandomPoint(0, MAX_POINT_DISTANCE, 0, MAX_POINT_DISTANCE);
        y = generateRandomPoint(0, MAX_POINT_DISTANCE, 0, MAX_POINT_DISTANCE);

        // Calculate the distance between the new point and the previous point
        distance += sqrt(x * x + y * y);

        // Draw the new point
        printf("Point (%.2f, %.2f)\n", x, y);

        // If the distance between the two points is greater than the point distance, break the loop
        if (distance > pointDistance) {
            break;
        }

        // Update the point distance
        pointDistance = generateRandomPoint(pointDistance, MAX_POINT_DISTANCE, 0, MAX_POINT_DISTANCE);
    }

    // Draw the last point
    printf("Point (%.2f, %.2f)\n", x, y);
}

int main() {
    generateFractal();
    return 0;
}