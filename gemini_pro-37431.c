//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Custom data type for a 2D point
typedef struct Point {
    int x;
    int y;
} Point;

// Custom data type for a line segment
typedef struct LineSegment {
    Point p1;
    Point p2;
} LineSegment;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if two line segments intersect
int intersect(LineSegment l1, LineSegment l2) {
    // Check if the line segments are parallel
    if ((l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) == (l2.p2.x - l2.p1.x) * (l1.p2.y - l1.p1.y)) {
        return 0;
    }

    // Calculate the intersection point using Cramer's rule
    double d = (l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x);
    double ua = ((l2.p2.x - l2.p1.x) * (l1.p1.y - l2.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p1.x - l2.p1.x)) / d;
    double ub = ((l1.p2.x - l1.p1.x) * (l1.p1.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l1.p1.x - l2.p1.x)) / d;

    // Check if the intersection point is on both line segments
    return (ua >= 0 && ua <= 1 && ub >= 0 && ub <= 1);
}

int main() {
    // Define two line segments
    LineSegment l1 = {{0, 0}, {10, 10}};
    LineSegment l2 = {{5, 5}, {15, 15}};

    // Check if the line segments intersect
    int result = intersect(l1, l2);

    // Print the result
    if (result) {
        printf("The line segments intersect.\n");
    } else {
        printf("The line segments do not intersect.\n");
    }

    return 0;
}