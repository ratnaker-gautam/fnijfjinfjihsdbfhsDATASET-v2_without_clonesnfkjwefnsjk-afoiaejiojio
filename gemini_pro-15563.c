//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the struct for a point in 2D space
typedef struct {
    double x;
    double y;
} point2d_t;

// Define the struct for a line segment in 2D space
typedef struct {
    point2d_t p1;
    point2d_t p2;
} line_segment_t;

// Function to check if two line segments intersect
int line_segments_intersect(const line_segment_t *l1, const line_segment_t *l2) {
    // Check if the two line segments are parallel
    if ((l1->p1.x - l1->p2.x) * (l2->p1.y - l2->p2.y) == (l1->p1.y - l1->p2.y) * (l2->p1.x - l2->p2.x)) {
        return 0;
    }

    // Compute the intersection point
    double x = (((l1->p1.x * l1->p2.y - l1->p1.y * l1->p2.x) * (l2->p1.x - l2->p2.x) - (l1->p1.x - l1->p2.x) * (l2->p1.x * l2->p2.y - l2->p1.y * l2->p2.x)) / ((l1->p1.x - l1->p2.x) * (l2->p1.y - l2->p2.y) - (l1->p1.y - l1->p2.y) * (l2->p1.x - l2->p2.x)));
    double y = (((l1->p1.x * l1->p2.y - l1->p1.y * l1->p2.x) * (l2->p1.y - l2->p2.y) - (l1->p1.y - l1->p2.y) * (l2->p1.x * l2->p2.y - l2->p1.y * l2->p2.x)) / ((l1->p1.x - l1->p2.x) * (l2->p1.y - l2->p2.y) - (l1->p1.y - l1->p2.y) * (l2->p1.x - l2->p2.x)));

    // Check if the intersection point is on both line segments
    if (x >= fmin(l1->p1.x, l1->p2.x) && x <= fmax(l1->p1.x, l1->p2.x) && y >= fmin(l1->p1.y, l1->p2.y) && y <= fmax(l1->p1.y, l1->p2.y) && x >= fmin(l2->p1.x, l2->p2.x) && x <= fmax(l2->p1.x, l2->p2.x) && y >= fmin(l2->p1.y, l2->p2.y) && y <= fmax(l2->p1.y, l2->p2.y)) {
        return 1;
    } else {
        return 0;
    }
}

// Function to test the line_segments_intersect function
int main() {
    // Define two line segments
    line_segment_t l1 = {{0.0, 0.0}, {1.0, 1.0}};
    line_segment_t l2 = {{0.5, 0.5}, {1.5, 1.5}};

    // Check if the two line segments intersect
    int intersect = line_segments_intersect(&l1, &l2);

    // Print the result
    if (intersect) {
        printf("The two line segments intersect.\n");
    } else {
        printf("The two line segments do not intersect.\n");
    }

    return 0;
}