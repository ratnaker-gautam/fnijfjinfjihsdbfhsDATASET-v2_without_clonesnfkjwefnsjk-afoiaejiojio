//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Define the structure of a line segment in 2D space
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

// Function to check if a point is on a line segment
int is_on_line(LineSegment l, Point p) {
    return (distance(l.p1, p) + distance(l.p2, p) == distance(l.p1, l.p2));
}

// Function to check if two line segments intersect
int do_intersect(LineSegment l1, LineSegment l2) {
    // Check if the two line segments are parallel
    if ((l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x) == (l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y)) {
        return 0;
    }

    // Check if the two line segments intersect
    double s1 = (l2.p2.x - l2.p1.x) * (l1.p1.y - l2.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p1.x - l2.p1.x);
    double s2 = (l2.p2.x - l2.p1.x) * (l1.p2.y - l2.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p2.x - l2.p1.x);

    return (s1 * s2 < 0) && (is_on_line(l1, l2.p1) || is_on_line(l1, l2.p2) || is_on_line(l2, l1.p1) || is_on_line(l2, l1.p2));
}

int main() {
    // Define two line segments
    LineSegment l1 = {{0, 0}, {1, 1}};
    LineSegment l2 = {{0, 1}, {1, 0}};

    // Check if the two line segments intersect
    if (do_intersect(l1, l2)) {
        printf("The two line segments intersect.\n");
    } else {
        printf("The two line segments do not intersect.\n");
    }

    return 0;
}