//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Elementary, my dear Watson!
// Let's investigate this geometric mystery.

// Define the structure for a point in 2D space.
typedef struct {
    double x;
    double y;
} Point;

// Define the structure for a line segment.
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Calculate the distance between two points.
double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Check if two line segments intersect.
int intersect(LineSegment l1, LineSegment l2) {
    // Compute the cross product of the vectors formed by the two line segments.
    double cross_product = (l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x);

    // If the cross product is zero, the lines are parallel.
    if (cross_product == 0) {
        return 0;
    }

    // Compute the parameters for the point of intersection.
    double t1 = ((l2.p2.x - l2.p1.x) * (l1.p1.y - l2.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p1.x - l2.p1.x)) / cross_product;
    double t2 = ((l1.p2.x - l1.p1.x) * (l1.p1.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l1.p1.x - l2.p1.x)) / cross_product;

    // Check if the point of intersection is within the bounds of the line segments.
    if (t1 >= 0 && t1 <= 1 && t2 >= 0 && t2 <= 1) {
        return 1;
    } else {
        return 0;
    }
}

// Main function to test the geometric algorithms.
int main() {
    // Define the line segments.
    LineSegment l1 = {{0, 0}, {10, 10}};
    LineSegment l2 = {{5, 5}, {15, 5}};

    // Check if the line segments intersect.
    int do_intersect = intersect(l1, l2);

    // Print the result.
    if (do_intersect) {
        printf("Elementary, my dear Watson! The line segments intersect.\n");
    } else {
        printf("The line segments do not intersect.\n");
    }

    return 0;
}