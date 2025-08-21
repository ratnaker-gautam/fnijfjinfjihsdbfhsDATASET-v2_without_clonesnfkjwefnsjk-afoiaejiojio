//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265
#define MAX_ITER 1000
#define SAMPLE_SIZE 100

// Function prototype
void generateRandomPoints(double points[][2], int n);
double calculateArea(double points[][2], int n);
void printPoints(double points[][2], int n);

int main() {
    srand(time(NULL));
    double points[SAMPLE_SIZE][2];
    
    printf("Generating random points within a unit square...\n");
    generateRandomPoints(points, SAMPLE_SIZE);
    
    printf("Random Points:\n");
    printPoints(points, SAMPLE_SIZE);
    
    double area = calculateArea(points, SAMPLE_SIZE);
    printf("Estimated Area under the curve: %.4f\n", area);

    return 0;
}

// Function to generate random points in a unit square
void generateRandomPoints(double points[][2], int n) {
    for (int i = 0; i < n; i++) {
        points[i][0] = (double)rand() / (double)RAND_MAX; // X coordinate
        points[i][1] = (double)rand() / (double)RAND_MAX; // Y coordinate
    }
}

// Function to calculate the area under the curve y = sin(PI * x) using random points
double calculateArea(double points[][2], int n) {
    int inside_curve = 0;
    for (int i = 0; i < n; i++) {
        // Check if the point is below the curve y = sin(PI * x)
        if (points[i][1] <= sin(PI * points[i][0])) {
            inside_curve++;
        }
    }
    // Area of the unit square is 1, thus the area under the curve is:
    return (double)inside_curve / (double)n; // Proportion of points under the curve
}

// Function to print all generated random points
void printPoints(double points[][2], int n) {
    for (int i = 0; i < n; i++) {
        printf("Point %d: (%.4f, %.4f)\n", i + 1, points[i][0], points[i][1]);
    }
}