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

// Function to calculate the area of a triangle given its vertices
double areaOfTriangle(Point a, Point b, Point c) {
    return fabs((a.x*(b.y - c.y) + b.x*(c.y - a.y) + c.x*(a.y - b.y)) / 2.0);
}

// Function to determine if a point is inside a triangle
int isPointInTriangle(Point p, Point a, Point b, Point c) {
    double A = areaOfTriangle(a, b, c);
    double A1 = areaOfTriangle(p, b, c);
    double A2 = areaOfTriangle(a, p, c);
    double A3 = areaOfTriangle(a, b, p);

    return (A == A1 + A2 + A3);
}

// Function to calculate the centroid of a triangle
Point centroid(Point a, Point b, Point c) {
    Point centroid;
    centroid.x = (a.x + b.x + c.x) / 3.0;
    centroid.y = (a.y + b.y + c.y) / 3.0;
    return centroid;
}

// Function to perform a simple test case with the provided functions
void testGeometricAlgorithms() {
    Point a = {0, 0};
    Point b = {4, 0};
    Point c = {2, 3};

    // Calculate the area of the triangle
    double area = areaOfTriangle(a, b, c);
    printf("Area of triangle ABC: %.2f\n", area);

    // Calculate the centroid of the triangle
    Point triCentroid = centroid(a, b, c);
    printf("Centroid of triangle ABC: (%.2f, %.2f)\n", triCentroid.x, triCentroid.y);

    // Test a point inside the triangle
    Point testPoint = {2, 1}; // This point is inside the triangle
    if (isPointInTriangle(testPoint, a, b, c)) {
        printf("Point (%.2f, %.2f) is inside the triangle ABC.\n", testPoint.x, testPoint.y);
    } else {
        printf("Point (%.2f, %.2f) is outside the triangle ABC.\n", testPoint.x, testPoint.y);
    }

    // Test a point outside the triangle
    testPoint.x = 5;
    testPoint.y = 2; // This point is outside the triangle
    if (isPointInTriangle(testPoint, a, b, c)) {
        printf("Point (%.2f, %.2f) is inside the triangle ABC.\n", testPoint.x, testPoint.y);
    } else {
        printf("Point (%.2f, %.2f) is outside the triangle ABC.\n", testPoint.x, testPoint.y);
    }
}

int main() {
    // Perform geometric algorithm tests
    testGeometricAlgorithms();
    return 0;
}