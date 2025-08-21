//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point in 2D space
typedef struct Point {
    double x;
    double y;
} Point;

// Define a line segment in 2D space
typedef struct LineSegment {
    Point p1;
    Point p2;
} LineSegment;

// Calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Check if two line segments intersect
int intersect(LineSegment l1, LineSegment l2) {
    // Check if the line segments are parallel
    if ((l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) == (l2.p2.x - l2.p1.x) * (l1.p2.y - l1.p1.y)) {
        return 0;
    }

    // Calculate the intersection point
    double x = ((l1.p2.x - l1.p1.x) * (l2.p1.x * l2.p2.y - l2.p2.x * l2.p1.y) - (l2.p2.x - l2.p1.x) * (l1.p1.x * l1.p2.y - l1.p2.x * l1.p1.y)) / ((l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) - (l2.p2.x - l2.p1.x) * (l1.p2.y - l1.p1.y));
    double y = ((l1.p2.y - l1.p1.y) * (l2.p1.x * l2.p2.y - l2.p2.x * l2.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p1.x * l1.p2.y - l1.p2.x * l1.p1.y)) / ((l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x) - (l2.p2.y - l2.p1.y) * (l1.p2.x - l1.p1.x));

    // Check if the intersection point is on both line segments
    if (x >= fmin(l1.p1.x, l1.p2.x) && x <= fmax(l1.p1.x, l1.p2.x) && y >= fmin(l1.p1.y, l1.p2.y) && y <= fmax(l1.p1.y, l1.p2.y) && x >= fmin(l2.p1.x, l2.p2.x) && x <= fmax(l2.p1.x, l2.p2.x) && y >= fmin(l2.p1.y, l2.p2.y) && y <= fmax(l2.p1.y, l2.p2.y)) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    // Define two line segments
    LineSegment l1 = {{0, 0}, {1, 1}};
    LineSegment l2 = {{0, 1}, {1, 0}};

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