//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: single-threaded
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point p1, p2;
} Line;

typedef struct {
    Point c;
    double r;
} Circle;

// Compute the distance between two points
double distance(Point p1, Point p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

// Compute the intersection point of two lines
Point intersection(Line l1, Line l2) {
    double x1 = l1.p1.x, y1 = l1.p1.y, x2 = l1.p2.x, y2 = l1.p2.y;
    double x3 = l2.p1.x, y3 = l2.p1.y, x4 = l2.p2.x, y4 = l2.p2.y;

    double denom = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
    if (denom == 0) return (Point) {-1, -1}; // Lines are parallel

    double t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / denom;
    double u = ((x2 - x1) * (y1 - y3) - (y2 - y1) * (x1 - x3)) / denom;

    if (t < 0 || t > 1 || u < 0 || u > 1) return (Point) {-1, -1}; // Lines do not intersect

    return (Point) {x1 + t * (x2 - x1), y1 + t * (y2 - y1)};
}

// Compute the tangent points of a circle and a line
Point tangent_points(Circle c, Line l) {
    double x1 = l.p1.x, y1 = l.p1.y, x2 = l.p2.x, y2 = l.p2.y;
    double x0 = c.c.x, y0 = c.c.y, r = c.r;

    double dx = x2 - x1, dy = y2 - y1;
    double dr = sqrt(dx * dx + dy * dy);
    double D = x0 * dy - y0 * dx;

    double discriminant = r * r * dr * dr - D * D;
    if (discriminant < 0) return (Point) {-1, -1}; // No tangent points

    double t1 = (D * dy + dx * sqrt(discriminant)) / (dr * dr);
    double t2 = (D * dy - dx * sqrt(discriminant)) / (dr * dr);

    return (Point) {x1 + t1 * dx, y1 + t1 * dy};
}

// Main function
int main() {
    // Define some points, lines, and circles
    Point p1 = {0, 0}, p2 = {10, 10};
    Line l1 = {p1, p2};
    Point p3 = {5, 5}, p4 = {15, 5};
    Line l2 = {p3, p4};
    Point c1 = {5, 5}, c2 = {10, 10};
    Circle circle1 = {c1, 5}, circle2 = {c2, 5};

    // Compute the distance between the two points
    double dist = distance(p1, p2);
    printf("Distance between (%lf, %lf) and (%lf, %lf): %lf\n", p1.x, p1.y, p2.x, p2.y, dist);

    // Compute the intersection point of the two lines
    Point intersection_point = intersection(l1, l2);
    if (intersection_point.x == -1 && intersection_point.y == -1) {
        printf("Lines are parallel\n");
    } else {
        printf("Intersection point of (%lf, %lf) and (%lf, %lf): (%lf, %lf)\n",
            l1.p1.x, l1.p1.y, l1.p2.x, l1.p2.y, intersection_point.x, intersection_point.y);
    }

    // Compute the tangent points of the circle and the line
    Point tangent_point = tangent_points(circle1, l1);
    if (tangent_point.x == -1 && tangent_point.y == -1) {
        printf("No tangent points\n");
    } else {
        printf("Tangent point of (%lf, %lf) and (%lf, %lf): (%lf, %lf)\n",
            circle1.c.x, circle1.c.y, l1.p1.x, l1.p2.x, tangent_point.x, tangent_point.y);
    }

    return 0;
}