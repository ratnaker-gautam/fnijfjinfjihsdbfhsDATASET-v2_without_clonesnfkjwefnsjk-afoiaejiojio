//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point p1, p2;
} LineSegment;

// Function to check if a point is on a line segment
int is_on_line_segment(Point p, LineSegment ls) {
    if (p.x >= fmin(ls.p1.x, ls.p2.x) && p.x <= fmax(ls.p1.x, ls.p2.x) &&
        p.y >= fmin(ls.p1.y, ls.p2.y) && p.y <= fmax(ls.p1.y, ls.p2.y)) {
        return 1;
    } else {
        return 0;
    }
}

// Function to check if two line segments intersect
int do_line_segments_intersect(LineSegment ls1, LineSegment ls2) {
    int d1 = (ls1.p2.x - ls1.p1.x) * (ls2.p2.y - ls2.p1.y) - (ls1.p2.y - ls1.p1.y) * (ls2.p2.x - ls2.p1.x);
    int d2 = (ls1.p2.x - ls1.p1.x) * (ls2.p1.y - ls2.p2.y) - (ls1.p2.y - ls1.p1.y) * (ls2.p1.x - ls2.p2.x);
    int d3 = (ls2.p2.x - ls2.p1.x) * (ls1.p2.y - ls1.p1.y) - (ls2.p2.y - ls2.p1.y) * (ls1.p2.x - ls1.p1.x);
    int d4 = (ls2.p2.x - ls2.p1.x) * (ls1.p1.y - ls1.p2.y) - (ls2.p2.y - ls2.p1.y) * (ls1.p1.x - ls1.p2.x);

    if (((d1 > 0 && d2 < 0) || (d1 < 0 && d2 > 0)) && ((d3 > 0 && d4 < 0) || (d3 < 0 && d4 > 0))) {
        return 1;
    } else if (d1 == 0 && is_on_line_segment(ls2.p1, ls1)) {
        return 1;
    } else if (d2 == 0 && is_on_line_segment(ls2.p2, ls1)) {
        return 1;
    } else if (d3 == 0 && is_on_line_segment(ls1.p1, ls2)) {
        return 1;
    } else if (d4 == 0 && is_on_line_segment(ls1.p2, ls2)) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    // Example usage
    LineSegment ls1 = {{0, 0}, {10, 10}};
    LineSegment ls2 = {{5, 5}, {15, 15}};

    if (do_line_segments_intersect(ls1, ls2)) {
        printf("The line segments intersect.\n");
    } else {
        printf("The line segments do not intersect.\n");
    }

    return 0;
}