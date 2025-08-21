//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: scalable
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
int doIntersect(LineSegment l1, LineSegment l2) {
    // Calculate the slope and y-intercept of each line segment
    double m1 = (l1.p2.y - l1.p1.y) / (l1.p2.x - l1.p1.x);
    double b1 = l1.p1.y - m1 * l1.p1.x;
    double m2 = (l2.p2.y - l2.p1.y) / (l2.p2.x - l2.p1.x);
    double b2 = l2.p1.y - m2 * l2.p1.x;

    // Check if the slopes are equal (parallel lines)
    if (m1 == m2) {
        // Check if the y-intercepts are equal (collinear lines)
        if (b1 == b2) {
            // Check if the line segments overlap
            if ((l1.p1.x <= l2.p2.x && l1.p2.x >= l2.p1.x) ||
                (l2.p1.x <= l1.p2.x && l2.p2.x >= l1.p1.x)) {
                return 1;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        // Calculate the point of intersection
        double x = (b2 - b1) / (m1 - m2);
        double y = m1 * x + b1;

        // Check if the point of intersection lies on both line segments
        if ((x >= l1.p1.x && x <= l1.p2.x) && (x >= l2.p1.x && x <= l2.p2.x) &&
            (y >= l1.p1.y && y <= l1.p2.y) && (y >= l2.p1.y && y <= l2.p2.y)) {
            return 1;
        } else {
            return 0;
        }
    }
}

// Function to test the doIntersect function
int main() {
    // Define two line segments
    LineSegment l1 = {{1, 1}, {5, 5}};
    LineSegment l2 = {{2, 2}, {6, 6}};

    // Check if the line segments intersect
    int intersect = doIntersect(l1, l2);

    // Print the result
    if (intersect) {
        printf("The line segments intersect.\n");
    } else {
        printf("The line segments do not intersect.\n");
    }

    return 0;
}