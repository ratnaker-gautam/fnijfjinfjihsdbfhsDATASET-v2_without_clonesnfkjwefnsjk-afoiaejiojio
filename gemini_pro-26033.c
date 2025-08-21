//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EPS 1e-9

typedef struct point {
    double x, y;
} point;

typedef struct line {
    point p1, p2;
} line;

typedef struct circle {
    point center;
    double radius;
} circle;

int equal(double a, double b) {
    return fabs(a - b) < EPS;
}

int ccw(point p1, point p2, point p3) {
    double dx1 = p2.x - p1.x;
    double dy1 = p2.y - p1.y;
    double dx2 = p3.x - p2.x;
    double dy2 = p3.y - p2.y;
    double t = dx1 * dy2 - dx2 * dy1;
    if (equal(t, 0)) return 0;
    return t > 0 ? 1 : -1;
}

int intersect_lines(line l1, line l2) {
    return ccw(l1.p1, l1.p2, l2.p1) != ccw(l1.p1, l1.p2, l2.p2) &&
           ccw(l2.p1, l2.p2, l1.p1) != ccw(l2.p1, l2.p2, l1.p2);
}

int intersect_line_circle(line l, circle c) {
    point v = {l.p2.x - l.p1.x, l.p2.y - l.p1.y};
    point w = {c.center.x - l.p1.x, c.center.y - l.p1.y};
    double c1 = v.x * w.x + v.y * w.y;
    if (c1 < 0) return 0;
    double c2 = v.x * v.x + v.y * v.y;
    double b = c1 / c2;
    point pb = {l.p1.x + b * v.x, l.p1.y + b * v.y};
    return equal(pb.x, c.center.x) && equal(pb.y, c.center.y) &&
           hypot(pb.x - l.p1.x, pb.y - l.p1.y) <= c.radius;
}

int main() {
    line l1 = {{0, 0}, {1, 1}};
    line l2 = {{0, 1}, {1, 0}};
    circle c = {{0.5, 0.5}, 0.5};
    printf("Lines intersect: %d\n", intersect_lines(l1, l2));
    printf("Line intersects circle: %d\n", intersect_line_circle(l1, c));
    return 0;
}