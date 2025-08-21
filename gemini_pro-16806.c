//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: complex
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

// Function to check if two line segments intersect
int do_line_segments_intersect(line_segment l1, line_segment l2) {
    // Calculate the cross product of the vectors formed by the two segments
    double cross_product = (l2.p2.x - l2.p1.x) * (l1.p2.y - l1.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p2.x - l1.p1.x);

    // Check if the cross product is zero. If it is, the segments are parallel and may or may not intersect.
    if (cross_product == 0) {
        return 0;
    }

    // Calculate the parametric values of the intersection point on each segment
    double t1 = ((l2.p2.x - l2.p1.x) * (l1.p1.y - l2.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p1.x - l2.p1.x)) / cross_product;
    double t2 = ((l1.p2.x - l1.p1.x) * (l1.p1.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l1.p1.x - l2.p1.x)) / cross_product;

    // Check if the parametric values are within the range [0, 1] for both segments. If they are, the segments intersect.
    return (t1 >= 0 && t1 <= 1 && t2 >= 0 && t2 <= 1);
}

// Function to test the line segment intersection function
int main() {
    // Define two line segments
    line_segment l1 = {{0, 0}, {1, 1}};
    line_segment l2 = {{0, 1}, {1, 0}};

    // Check if the line segments intersect
    int do_intersect = do_line_segments_intersect(l1, l2);

    // Print the result
    if (do_intersect) {
        printf("The line segments intersect.\n");
    } else {
        printf("The line segments do not intersect.\n");
    }

    return 0;
}