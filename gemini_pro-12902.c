//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a point
typedef struct point {
    double x, y;
} point;

// Define the structure of a line segment
typedef struct line_segment {
    point p1, p2;
} line_segment;

// Function to check if two line segments intersect
int check_intersection(line_segment l1, line_segment l2) {
    // Compute the cross product of the vectors connecting the four points
    double c1 = (l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x);
    double c2 = (l1.p2.x - l1.p1.x) * (l2.p1.y - l1.p1.y) - (l1.p2.y - l1.p1.y) * (l2.p1.x - l1.p1.x);
    double c3 = (l2.p2.x - l2.p1.x) * (l1.p2.y - l1.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p2.x - l1.p1.x);
    double c4 = (l2.p2.x - l2.p1.x) * (l1.p1.y - l2.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p1.x - l2.p1.x);

    // Check if the cross products have opposite signs
    if ((c1 > 0 && c2 < 0) || (c1 < 0 && c2 > 0) || (c3 > 0 && c4 < 0) || (c3 < 0 && c4 > 0)) {
        return 1;
    } else {
        return 0;
    }
}

// Function to find the intersection point of two line segments
point find_intersection(line_segment l1, line_segment l2) {
    // Compute the coefficients of the line equations
    double a1 = l1.p2.y - l1.p1.y;
    double b1 = l1.p1.x - l1.p2.x;
    double c1 = a1 * l1.p1.x + b1 * l1.p1.y;
    double a2 = l2.p2.y - l2.p1.y;
    double b2 = l2.p1.x - l2.p2.x;
    double c2 = a2 * l2.p1.x + b2 * l2.p1.y;

    // Compute the determinant of the coefficient matrix
    double det = a1 * b2 - a2 * b1;

    // Check if the determinant is zero
    if (det == 0) {
        printf("The line segments are parallel or coincident.\n");
        exit(1);
    }

    // Compute the intersection point
    double x = (b2 * c1 - b1 * c2) / det;
    double y = (a1 * c2 - a2 * c1) / det;

    // Return the intersection point
    point intersection;
    intersection.x = x;
    intersection.y = y;
    return intersection;
}

// Main function
int main() {
    // Define two line segments
    line_segment l1;
    l1.p1.x = 0;
    l1.p1.y = 0;
    l1.p2.x = 1;
    l1.p2.y = 1;

    line_segment l2;
    l2.p1.x = 0;
    l2.p1.y = 1;
    l2.p2.x = 1;
    l2.p2.y = 0;

    // Check if the line segments intersect
    int intersect = check_intersection(l1, l2);

    // Print the result
    if (intersect) {
        printf("The line segments intersect.\n");

        // Find the intersection point
        point intersection = find_intersection(l1, l2);

        // Print the intersection point
        printf("Intersection point: (%f, %f)\n", intersection.x, intersection.y);
    } else {
        printf("The line segments do not intersect.\n");
    }

    return 0;
}