//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct point {
    double x;
    double y;
};

struct line {
    struct point p1;
    struct point p2;
};

struct circle {
    struct point center;
    double radius;
};

double dot_product(struct point a, struct point b) {
    return a.x * b.x + a.y * b.y;
}

double cross_product(struct point a, struct point b) {
    return a.x * b.y - a.y * b.x;
}

double distance_between_points(struct point a, struct point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double distance_between_line_and_point(struct line l, struct point p) {
    struct point v = {l.p2.x - l.p1.x, l.p2.y - l.p1.y};
    struct point w = {p.x - l.p1.x, p.y - l.p1.y};
    double c1 = dot_product(w, v);
    double c2 = dot_product(v, v);
    double b = c1 / c2;
    struct point pb = {l.p1.x + b * v.x, l.p1.y + b * v.y};
    return distance_between_points(p, pb);
}

double distance_between_lines(struct line l1, struct line l2) {
    struct point v1 = {l1.p2.x - l1.p1.x, l1.p2.y - l1.p1.y};
    struct point v2 = {l2.p2.x - l2.p1.x, l2.p2.y - l2.p1.y};
    double c1 = dot_product(v1, v2);
    double c2 = dot_product(v1, v1);
    double c3 = dot_product(v2, v2);
    double d = c1 * c1 - c2 * c3;
    if (d == 0) {
        return distance_between_line_and_point(l1, l2.p1);
    }
    double b1 = (c1 * dot_product(l2.p1, v2) - c2 * dot_product(l1.p1, v2)) / d;
    double b2 = (c1 * dot_product(l1.p1, v1) - c3 * dot_product(l1.p1, v2)) / d;
    struct point p1 = {l1.p1.x + b1 * v1.x, l1.p1.y + b1 * v1.y};
    struct point p2 = {l2.p1.x + b2 * v2.x, l2.p1.y + b2 * v2.y};
    return distance_between_points(p1, p2);
}

double distance_between_circle_and_point(struct circle c, struct point p) {
    return fabs(distance_between_points(c.center, p) - c.radius);
}

double distance_between_circles(struct circle c1, struct circle c2) {
    return fabs(distance_between_points(c1.center, c2.center) - c1.radius - c2.radius);
}

int main() {
    struct point p1 = {0, 0};
    struct point p2 = {1, 1};
    struct point p3 = {2, 2};
    struct line l1 = {{0, 0}, {1, 1}};
    struct line l2 = {{1, 1}, {2, 2}};
    struct circle c1 = {{0, 0}, 1};
    struct circle c2 = {{1, 1}, 1};

    printf("Distance between points p1 and p2: %f\n", distance_between_points(p1, p2));
    printf("Distance between line l1 and point p3: %f\n", distance_between_line_and_point(l1, p3));
    printf("Distance between lines l1 and l2: %f\n", distance_between_lines(l1, l2));
    printf("Distance between circle c1 and point p2: %f\n", distance_between_circle_and_point(c1, p2));
    printf("Distance between circles c1 and c2: %f\n", distance_between_circles(c1, c2));

    return 0;
}