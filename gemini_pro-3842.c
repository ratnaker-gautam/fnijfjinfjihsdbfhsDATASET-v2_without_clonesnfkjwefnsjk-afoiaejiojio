//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a point in 2D space
typedef struct point {
    double x;
    double y;
} point;

// Structure to represent a line segment
typedef struct line_segment {
    point p1;
    point p2;
} line_segment;

// Function to check if two points are equal
int point_equal(point p1, point p2) {
    return (p1.x == p2.x && p1.y == p2.y);
}

// Function to calculate the distance between two points
double distance(point p1, point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

// Function to check if a point lies on a line segment
int point_on_line_segment(point p, line_segment l) {
    return (distance(p, l.p1) + distance(p, l.p2) == distance(l.p1, l.p2));
}

// Function to check if two line segments intersect
int line_segments_intersect(line_segment l1, line_segment l2) {
    // Check if the line segments are parallel
    if ((l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) == (l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x)) {
        return 0;
    }

    // Check if the line segments intersect properly
    double t1 = ((l2.p2.x - l2.p1.x) * (l1.p1.y - l2.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p1.x - l2.p1.x)) / ((l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x));
    double t2 = ((l1.p2.x - l1.p1.x) * (l1.p1.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l1.p1.x - l2.p1.x)) / ((l2.p2.x - l2.p1.x) * (l1.p2.y - l1.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p2.x - l1.p1.x));

    if (t1 >= 0 && t1 <= 1 && t2 >= 0 && t2 <= 1) {
        return 1;
    }

    // Check if the line segments intersect at an endpoint
    if (point_equal(l1.p1, l2.p1) || point_equal(l1.p1, l2.p2) || point_equal(l1.p2, l2.p1) || point_equal(l1.p2, l2.p2)) {
        return 1;
    }

    // Otherwise, the line segments do not intersect
    return 0;
}

int main() {
    // Define two line segments
    line_segment l1 = {{0, 0}, {1, 1}};
    line_segment l2 = {{0, 1}, {1, 0}};

    // Check if the line segments intersect
    if (line_segments_intersect(l1, l2)) {
        printf("The line segments intersect.\n");
    } else {
        printf("The line segments do not intersect.\n");
    }

    return 0;
}