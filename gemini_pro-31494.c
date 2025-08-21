//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: synchronous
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
int is_on_line_segment(Point p, LineSegment ls) {
    // Check if the point is on the same line as the line segment
    double dx = ls.p2.x - ls.p1.x;
    double dy = ls.p2.y - ls.p1.y;
    double t = ((p.x - ls.p1.x) * dx + (p.y - ls.p1.y) * dy) / (dx * dx + dy * dy);
    if (t < 0 || t > 1) {
        return 0;
    }

    // Check if the point is between the endpoints of the line segment
    double dist_to_p1 = distance(p, ls.p1);
    double dist_to_p2 = distance(p, ls.p2);
    double dist_between_p1_and_p2 = distance(ls.p1, ls.p2);
    if (fabs(dist_to_p1 + dist_to_p2 - dist_between_p1_and_p2) < 1e-6) {
        return 1;
    }

    return 0;
}

// Function to find the intersection point of two line segments
Point intersection_point(LineSegment ls1, LineSegment ls2) {
    // Check if the two line segments intersect
    double dx1 = ls1.p2.x - ls1.p1.x;
    double dy1 = ls1.p2.y - ls1.p1.y;
    double dx2 = ls2.p2.x - ls2.p1.x;
    double dy2 = ls2.p2.y - ls2.p1.y;
    double det = dx1 * dy2 - dx2 * dy1;
    if (fabs(det) < 1e-6) {
        return (Point) {-1, -1}; // The two line segments are parallel or collinear
    }

    // Calculate the intersection point
    double t1 = ((ls2.p1.x - ls1.p1.x) * dy2 - (ls2.p1.y - ls1.p1.y) * dx2) / det;
    Point p = {ls1.p1.x + t1 * dx1, ls1.p1.y + t1 * dy1};

    // Check if the intersection point is on both line segments
    if (is_on_line_segment(p, ls1) && is_on_line_segment(p, ls2)) {
        return p;
    }

    return (Point) {-1, -1}; // The two line segments do not intersect
}

// Function to test the above functions
int main() {
    // Define two line segments
    LineSegment ls1 = {{1, 1}, {3, 3}};
    LineSegment ls2 = {{2, 2}, {4, 4}};

    // Check if the two line segments intersect
    Point intersection = intersection_point(ls1, ls2);
    if (intersection.x == -1 && intersection.y == -1) {
        printf("The two line segments do not intersect.\n");
    } else {
        printf("The intersection point is (%f, %f).\n", intersection.x, intersection.y);
    }

    return 0;
}