//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: rigorous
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
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line segment
int is_on_line_segment(Point p, LineSegment ls) {
    // Check if the point is on the line
    if (ls.p1.x == ls.p2.x && p.x == ls.p1.x) {
        // Check if the point is between the endpoints of the line segment
        return (p.y >= fmin(ls.p1.y, ls.p2.y) && p.y <= fmax(ls.p1.y, ls.p2.y));
    } else if (ls.p1.y == ls.p2.y && p.y == ls.p1.y) {
        // Check if the point is between the endpoints of the line segment
        return (p.x >= fmin(ls.p1.x, ls.p2.x) && p.x <= fmax(ls.p1.x, ls.p2.x));
    }
    return 0;
}

// Function to check if two line segments intersect
int do_intersect(LineSegment ls1, LineSegment ls2) {
    // Check if the endpoints of one line segment lie on the other line segment
    if (is_on_line_segment(ls1.p1, ls2) || is_on_line_segment(ls1.p2, ls2) || is_on_line_segment(ls2.p1, ls1) || is_on_line_segment(ls2.p2, ls1)) {
        return 1;
    }

    // Calculate the slopes of the two line segments
    double m1 = (ls1.p2.y - ls1.p1.y) / (ls1.p2.x - ls1.p1.x);
    double m2 = (ls2.p2.y - ls2.p1.y) / (ls2.p2.x - ls2.p1.x);

    // Check if the slopes are equal
    if (m1 == m2) {
        return 0;
    }

    // Calculate the y-intercepts of the two line segments
    double c1 = ls1.p1.y - m1 * ls1.p1.x;
    double c2 = ls2.p1.y - m2 * ls2.p1.x;

    // Check if the y-intercepts are equal
    if (c1 == c2) {
        return 0;
    }

    // Calculate the x-coordinate of the intersection point
    double x = (c2 - c1) / (m1 - m2);

    // Check if the x-coordinate of the intersection point is between the endpoints of both line segments
    if (x >= fmin(ls1.p1.x, ls1.p2.x) && x <= fmax(ls1.p1.x, ls1.p2.x) && x >= fmin(ls2.p1.x, ls2.p2.x) && x <= fmax(ls2.p1.x, ls2.p2.x)) {
        return 1;
    }

    return 0;
}

// Main function
int main() {
    // Define two line segments
    LineSegment ls1 = {{0, 0}, {1, 1}};
    LineSegment ls2 = {{0, 1}, {1, 0}};

    // Check if the two line segments intersect
    int intersect = do_intersect(ls1, ls2);

    // Print the result
    if (intersect) {
        printf("The two line segments intersect.\n");
    } else {
        printf("The two line segments do not intersect.\n");
    }

    return 0;
}