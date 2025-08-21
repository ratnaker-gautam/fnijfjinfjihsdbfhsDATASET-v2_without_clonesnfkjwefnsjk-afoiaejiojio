//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Point structure
typedef struct {
    double x;
    double y;
} Point;

// Line segment structure
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Function to check if two points are equal
int arePointsEqual(Point p1, Point p2) {
    return (p1.x == p2.x && p1.y == p2.y);
}

// Function to calculate the distance between two points
double distanceBetweenPoints(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line segment
int isPointOnLineSegment(Point p, LineSegment l) {
    return (distanceBetweenPoints(p, l.p1) + distanceBetweenPoints(p, l.p2) == distanceBetweenPoints(l.p1, l.p2));
}

// Function to check if two line segments intersect
int doLineSegmentsIntersect(LineSegment l1, LineSegment l2) {
    // Check if the line segments are parallel
    if ((l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) == (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x)) {
        return 0;
    }

    // Check if the line segments are collinear
    if (isPointOnLineSegment(l1.p1, l2) || isPointOnLineSegment(l1.p2, l2) || isPointOnLineSegment(l2.p1, l1) || isPointOnLineSegment(l2.p2, l1)) {
        return 1;
    }

    // Check if the line segments intersect
    double d1 = (l1.p1.x - l2.p1.x) * (l2.p2.y - l2.p1.y) - (l1.p1.y - l2.p1.y) * (l2.p2.x - l2.p1.x);
    double d2 = (l1.p2.x - l2.p1.x) * (l2.p2.y - l2.p1.y) - (l1.p2.y - l2.p1.y) * (l2.p2.x - l2.p1.x);
    double d3 = (l2.p1.x - l1.p1.x) * (l1.p2.y - l1.p1.y) - (l2.p1.y - l1.p1.y) * (l1.p2.x - l1.p1.x);
    double d4 = (l2.p2.x - l1.p1.x) * (l1.p2.y - l1.p1.y) - (l2.p2.y - l1.p1.y) * (l1.p2.x - l1.p1.x);

    return ((d1 > 0 && d2 < 0) || (d1 < 0 && d2 > 0)) && ((d3 > 0 && d4 < 0) || (d3 < 0 && d4 > 0));
}

// Function to find the intersection point of two line segments
Point intersectionPoint(LineSegment l1, LineSegment l2) {
    double x1 = l1.p1.x;
    double y1 = l1.p1.y;
    double x2 = l1.p2.x;
    double y2 = l1.p2.y;
    double x3 = l2.p1.x;
    double y3 = l2.p1.y;
    double x4 = l2.p2.x;
    double y4 = l2.p2.y;

    double d = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
    if (d == 0) {
        return (Point){-1, -1}; // The line segments are parallel
    }

    double t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / d;
    double u = ((x2 - x1) * (y1 - y3) - (y2 - y1) * (x1 - x3)) / d;

    return (Point){x1 + t * (x2 - x1), y1 + t * (y2 - y1)};
}

// Main function
int main() {
    // Create two line segments
    LineSegment l1 = {{0, 0}, {10, 10}};
    LineSegment l2 = {{5, 5}, {15, 5}};

    // Check if the line segments intersect
    if (doLineSegmentsIntersect(l1, l2)) {
        // Find the intersection point
        Point intersection = intersectionPoint(l1, l2);

        // Print the intersection point
        printf("The intersection point is (%f, %f)\n", intersection.x, intersection.y);
    } else {
        // The line segments do not intersect
        printf("The line segments do not intersect\n");
    }

    return 0;
}