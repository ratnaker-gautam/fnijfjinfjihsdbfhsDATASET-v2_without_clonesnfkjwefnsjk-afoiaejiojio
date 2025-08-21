//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a point in 2D space
typedef struct point {
    double x;
    double y;
} point;

// Define the structure of a line segment in 2D space
typedef struct line_segment {
    point p1;
    point p2;
} line_segment;

// Define the function to check if two line segments intersect
int do_line_segments_intersect(line_segment l1, line_segment l2) {
    // Check if the two line segments are parallel
    if ((l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) - (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x) == 0) {
        return 0;
    }

    // Check if the two line segments intersect
    double t1 = ((l2.p1.x - l2.p2.x) * (l1.p1.y - l2.p1.y) - (l2.p1.y - l2.p2.y) * (l1.p1.x - l2.p1.x)) / ((l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) - (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x));
    double t2 = ((l1.p1.x - l1.p2.x) * (l1.p1.y - l2.p1.y) - (l1.p1.y - l1.p2.y) * (l1.p1.x - l2.p1.x)) / ((l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) - (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x));

    if (t1 >= 0 && t1 <= 1 && t2 >= 0 && t2 <= 1) {
        return 1;
    }

    // The two line segments do not intersect
    return 0;
}

// Define the main function
int main() {
    // Define two line segments
    line_segment l1 = {{0, 0}, {1, 1}};
    line_segment l2 = {{0, 1}, {1, 0}};

    // Check if the two line segments intersect
    if (do_line_segments_intersect(l1, l2)) {
        printf("The two line segments intersect\n");
    } else {
        printf("The two line segments do not intersect\n");
    }

    return 0;
}