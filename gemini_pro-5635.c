//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Define a line segment
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line segment
int pointOnLineSegment(Point p, LineSegment ls) {
    // Check if the point is between the endpoints of the line segment
    if (p.x >= fmin(ls.p1.x, ls.p2.x) && p.x <= fmax(ls.p1.x, ls.p2.x) &&
        p.y >= fmin(ls.p1.y, ls.p2.y) && p.y <= fmax(ls.p1.y, ls.p2.y)) {
        return 1;
    } else {
        return 0;
    }
}

// Function to check if two line segments intersect
int lineSegmentsIntersect(LineSegment ls1, LineSegment ls2) {
    // Check if the endpoints of one line segment are on the other line segment
    if (pointOnLineSegment(ls1.p1, ls2) || pointOnLineSegment(ls1.p2, ls2)) {
        return 1;
    } else if (pointOnLineSegment(ls2.p1, ls1) || pointOnLineSegment(ls2.p2, ls1)) {
        return 1;
    }

    // Calculate the orientation of the points
    int o1 = (ls1.p2.y - ls1.p1.y) * (ls2.p2.x - ls1.p2.x) -
            (ls1.p2.x - ls1.p1.x) * (ls2.p2.y - ls1.p2.y);
    int o2 = (ls2.p2.y - ls2.p1.y) * (ls1.p2.x - ls2.p2.x) -
            (ls2.p2.x - ls2.p1.x) * (ls1.p2.y - ls2.p2.y);
    int o3 = (ls1.p1.y - ls2.p1.y) * (ls2.p2.x - ls1.p1.x) -
            (ls1.p1.x - ls2.p1.x) * (ls2.p2.y - ls1.p1.y);
    int o4 = (ls2.p1.y - ls1.p1.y) * (ls1.p2.x - ls2.p1.x) -
            (ls2.p1.x - ls1.p1.x) * (ls1.p2.y - ls2.p1.y);

    // Check if the orientations are different
    if (o1 != o2 && o3 != o4) {
        return 1;
    }

    // Check if the orientations are collinear and the points are on different sides of the line
    else if (o1 == 0 && pointOnLineSegment(ls1.p1, ls2)) {
        return 1;
    } else if (o2 == 0 && pointOnLineSegment(ls1.p2, ls2)) {
        return 1;
    } else if (o3 == 0 && pointOnLineSegment(ls2.p1, ls1)) {
        return 1;
    } else if (o4 == 0 && pointOnLineSegment(ls2.p2, ls1)) {
        return 1;
    }

    // Otherwise, the line segments do not intersect
    else {
        return 0;
    }
}

// Main function
int main() {
    // Define two line segments
    LineSegment ls1 = {{0, 0}, {1, 1}};
    LineSegment ls2 = {{0, 1}, {1, 0}};

    // Check if the line segments intersect
    if (lineSegmentsIntersect(ls1, ls2)) {
        printf("The line segments intersect.\n");
    } else {
        printf("The line segments do not intersect.\n");
    }

    return 0;
}