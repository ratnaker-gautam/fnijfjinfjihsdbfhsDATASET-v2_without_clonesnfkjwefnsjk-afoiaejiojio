//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a point in 2D space
typedef struct Point {
    double x;
    double y;
} Point;

// Structure to represent a line segment
typedef struct LineSegment {
    Point p1;
    Point p2;
} LineSegment;

// Function to check if two line segments intersect
int do_line_segments_intersect(LineSegment l1, LineSegment l2) {
    // Check if the lines are parallel
    if ((l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) - (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x) == 0) {
        return 0;
    }

    // Check if the segments intersect
    double s1 = (l2.p1.x - l2.p2.x) * (l1.p1.y - l2.p1.y) - (l2.p1.y - l2.p2.y) * (l1.p1.x - l2.p1.x);
    double s2 = (l2.p1.x - l2.p2.x) * (l1.p2.y - l2.p1.y) - (l2.p1.y - l2.p2.y) * (l1.p2.x - l2.p1.x);
    double t1 = (l1.p1.x - l1.p2.x) * (l2.p1.y - l1.p1.y) - (l1.p1.y - l1.p2.y) * (l2.p1.x - l1.p1.x);
    double t2 = (l1.p1.x - l1.p2.x) * (l2.p2.y - l1.p1.y) - (l1.p1.y - l1.p2.y) * (l2.p2.x - l1.p1.x);

    return (s1 * s2 < 0) && (t1 * t2 < 0);
}

// Function to find the intersection point of two line segments
Point find_intersection_point(LineSegment l1, LineSegment l2) {
    // Check if the lines are parallel
    if ((l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) - (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x) == 0) {
        return (Point) { -1, -1 };
    }

    // Find the intersection point
    double s1 = (l2.p1.x - l2.p2.x) * (l1.p1.y - l2.p1.y) - (l2.p1.y - l2.p2.y) * (l1.p1.x - l2.p1.x);
    double s2 = (l2.p1.x - l2.p2.x) * (l1.p2.y - l2.p1.y) - (l2.p1.y - l2.p2.y) * (l1.p2.x - l2.p1.x);
    double t1 = (l1.p1.x - l1.p2.x) * (l2.p1.y - l1.p1.y) - (l1.p1.y - l1.p2.y) * (l2.p1.x - l1.p1.x);
    double t2 = (l1.p1.x - l1.p2.x) * (l2.p2.y - l1.p1.y) - (l1.p1.y - l1.p2.y) * (l2.p2.x - l1.p1.x);

    double x = l1.p1.x + (t1 * (l1.p2.x - l1.p1.x)) / t2;
    double y = l1.p1.y + (t1 * (l1.p2.y - l1.p1.y)) / t2;

    return (Point) { x, y };
}

// Function to test the line segment intersection algorithm
int main() {
    // Define two line segments
    LineSegment l1 = {{0, 0}, {1, 1}};
    LineSegment l2 = {{0, 1}, {1, 0}};

    // Check if the line segments intersect
    int intersect = do_line_segments_intersect(l1, l2);

    // Print the result
    if (intersect) {
        printf("The line segments intersect.\n");
    } else {
        printf("The line segments do not intersect.\n");
    }

    // Find the intersection point
    Point intersection_point = find_intersection_point(l1, l2);

    // Print the intersection point
    printf("The intersection point is (%f, %f).\n", intersection_point.x, intersection_point.y);

    return 0;
}