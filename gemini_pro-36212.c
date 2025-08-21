//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line segment
int isPointOnLineSegment(Point p, LineSegment ls) {
    double dx = ls.p2.x - ls.p1.x;
    double dy = ls.p2.y - ls.p1.y;
    double t = ((p.x - ls.p1.x) * dx + (p.y - ls.p1.y) * dy) / (dx * dx + dy * dy);
    return t >= 0 && t <= 1;
}

// Function to find the closest point on a line segment to a point
Point closestPointOnLineSegment(Point p, LineSegment ls) {
    double dx = ls.p2.x - ls.p1.x;
    double dy = ls.p2.y - ls.p1.y;
    double t = ((p.x - ls.p1.x) * dx + (p.y - ls.p1.y) * dy) / (dx * dx + dy * dy);
    return (Point){ls.p1.x + t * dx, ls.p1.y + t * dy};
}

// Function to find the intersection point of two line segments
Point intersectionPoint(LineSegment ls1, LineSegment ls2) {
    double dx1 = ls1.p2.x - ls1.p1.x;
    double dy1 = ls1.p2.y - ls1.p1.y;
    double dx2 = ls2.p2.x - ls2.p1.x;
    double dy2 = ls2.p2.y - ls2.p1.y;
    double det = dx1 * dy2 - dx2 * dy1;
    if (det == 0) {
        return (Point){-1, -1}; // Lines are parallel or colinear
    }
    double t1 = ((ls2.p1.x - ls1.p1.x) * dy2 - (ls2.p1.y - ls1.p1.y) * dx2) / det;
    double t2 = ((ls1.p1.x - ls2.p1.x) * dy1 - (ls1.p1.y - ls2.p1.y) * dx1) / det;
    if (t1 >= 0 && t1 <= 1 && t2 >= 0 && t2 <= 1) {
        return (Point){ls1.p1.x + t1 * dx1, ls1.p1.y + t1 * dy1}; // Lines intersect
    } else {
        return (Point){-1, -1}; // Lines do not intersect
    }
}

int main() {
    // Define two line segments
    LineSegment ls1 = {{0, 0}, {1, 1}};
    LineSegment ls2 = {{0, 1}, {1, 0}};

    // Find the intersection point of the two line segments
    Point intersection = intersectionPoint(ls1, ls2);

    // Print the intersection point
    printf("Intersection point: (%f, %f)\n", intersection.x, intersection.y);

    return 0;
}