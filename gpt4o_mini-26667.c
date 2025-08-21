//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to represent a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Function to calculate the distance between two points
double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Function to check if three points make a right angle
int isRightAngle(Point a, Point b, Point c) {
    double d1 = distance(a, b);
    double d2 = distance(b, c);
    double d3 = distance(a, c);

    // Use the Pythagorean theorem to check for a right angle
    return fabs((d1 * d1 + d2 * d2) - (d3 * d3)) < 1e-9 ||
           fabs((d1 * d1 + d3 * d3) - (d2 * d2)) < 1e-9 ||
           fabs((d2 * d2 + d3 * d3) - (d1 * d1)) < 1e-9;
}

// Function to check if a point is inside a circle
int isInsideCircle(Point p, Point center, double radius) {
    return distance(p, center) <= radius;
}

// Function to generate random points
void generateRandomPoints(Point *points, int numPoints) {
    for(int i = 0; i < numPoints; i++) {
        points[i].x = (double)(rand() % 100);
        points[i].y = (double)(rand() % 100);
    }
}

// Function to display the points
void displayPoints(Point *points, int numPoints) {
    printf("Points:\n");
    for (int i = 0; i < numPoints; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, points[i].x, points[i].y);
    }
}

// Function to find the right angles and the center of a circle from three points
void findRightAnglesAndCircleCenter(Point *points, int numPoints) {
    for (int i = 0; i < numPoints; i++) {
        for (int j = i + 1; j < numPoints; j++) {
            for (int k = j + 1; k < numPoints; k++) {
                if (isRightAngle(points[i], points[j], points[k])) {
                    // Calculate the center of the circle forming from these points
                    double cx = (points[i].x + points[j].x + points[k].x) / 3;
                    double cy = (points[i].y + points[j].y + points[k].y) / 3;
                    double radius = distance(points[i], (Point){cx, cy});
                    
                    printf("Right Angle Detected: ");
                    printf("Point A (%.2f, %.2f), Point B (%.2f, %.2f), Point C (%.2f, %.2f)\n", 
                           points[i].x, points[i].y, 
                           points[j].x, points[j].y, 
                           points[k].x, points[k].y);
                    printf("Circle Center: (%.2f, %.2f) with radius: %.2f\n", cx, cy, radius);
                }
            }
        }
    }
}

int main() {
    int numPoints = 10;
    Point *points = (Point *)malloc(numPoints * sizeof(Point));
    
    if (points == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // Seed random number generator
    srand(time(NULL));

    // Generate random points
    generateRandomPoints(points, numPoints);
    
    // Display generated points
    displayPoints(points, numPoints);
    
    // Find right angles and circles
    findRightAnglesAndCircleCenter(points, numPoints);
    
    // Free allocated memory
    free(points);
    
    return 0;
}