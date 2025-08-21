//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Function to calculate the distance between two points
double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

// Function to find the centroid of a set of points
Point findCentroid(Point points[], int n) {
    Point centroid = {0, 0};
    for (int i = 0; i < n; i++) {
        centroid.x += points[i].x;
        centroid.y += points[i].y;
    }
    centroid.x /= n;
    centroid.y /= n;
    return centroid;
}

// Function to check if a point lies within a given circle
int isPointInCircle(Point circleCenter, double radius, Point p) {
    return distance(circleCenter, p) <= radius;
}

// Function to find the area of a triangle given by three points
double triangleArea(Point a, Point b, Point c) {
    return fabs((a.x*(b.y-c.y) + b.x*(c.y-a.y) + c.x*(a.y-b.y)) / 2.0);
}

// Function to check if the point P lies inside the triangle formed by A, B, and C
int isPointInTriangle(Point A, Point B, Point C, Point P) {
    double areaABC = triangleArea(A, B, C);
    double areaABP = triangleArea(A, B, P);
    double areaBCP = triangleArea(B, C, P);
    double areaCAP = triangleArea(C, A, P);
    
    return (areaABC == areaABP + areaBCP + areaCAP);
}

// Main function to demonstrate the geometric algorithms
int main() {
    // Sample points for testing
    Point points[10];
    int n = 10;

    // Initialize some random points
    printf("Random Points:\n");
    for (int i = 0; i < n; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
        printf("Point %d: (%.2f, %.2f)\n", i + 1, points[i].x, points[i].y);
    }

    // Calculate and print the centroid
    Point centroid = findCentroid(points, n);
    printf("\nCentroid: (%.2f, %.2f)\n", centroid.x, centroid.y);
    
    // Define circle properties
    Point circleCenter = {50, 50};
    double radius = 30.0;
    printf("\nCircle Center: (%.2f, %.2f), Radius: %.2f\n", circleCenter.x, circleCenter.y, radius);
    
    // Check if random points are inside the circle
    printf("Points inside circle:\n");
    for (int i = 0; i < n; i++) {
        if (isPointInCircle(circleCenter, radius, points[i])) {
            printf("Point %d: (%.2f, %.2f) is inside the circle.\n", i + 1, points[i].x, points[i].y);
        }
    }

    // Define triangle points
    Point A = {10, 10};
    Point B = {30, 10};
    Point C = {20, 40};
    
    printf("\nTriangle Points:\n");
    printf("A: (%.2f, %.2f)\n", A.x, A.y);
    printf("B: (%.2f, %.2f)\n", B.x, B.y);
    printf("C: (%.2f, %.2f)\n", C.x, C.y);
    
    // Check random points if they lie inside the triangle formed by A, B, C
    printf("Points inside the triangle ABC:\n");
    for (int i = 0; i < n; i++) {
        if (isPointInTriangle(A, B, C, points[i])) {
            printf("Point %d: (%.2f, %.2f) is inside the triangle.\n", i + 1, points[i].x, points[i].y);
        }
    }

    return 0;
}