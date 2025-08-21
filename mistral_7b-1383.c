//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: excited
#include <stdio.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

Point intersection(Point p1, Point p2, Point q1, Point q2) {
    double a1 = p2.y - p1.y;
    double b1 = p1.x - p2.x;
    double c1 = a1 * p1.x + b1 * p1.y;

    double a2 = q2.y - q1.y;
    double b2 = p1.x - q1.x;
    double c2 = a2 * q1.x + b2 * q1.y;

    double delta = a1 * b2 - a2 * b1;
    if (delta == 0) {
        printf("Error: lines are parallel and have no intersection.\n");
        Point result = {NAN, NAN};
        return result;
    }

    double x = (b2 * c1 - b1 * c2) / delta;
    double y = (a1 * c2 - a2 * c1) / delta;

    Point result = {x, y};
    return result;
}

int main() {
    Point p1 = {1.0, 2.0};
    Point p2 = {4.0, 6.0};
    Point q1 = {3.0, 5.0};
    Point q2 = {5.0, 7.0};

    Point ip = intersection(p1, p2, q1, q2);

    if (isnan(ip.x) || isnan(ip.y)) {
        printf("Error: lines do not intersect.\n");
    } else {
        printf("Intersection point: (%lf, %lf)\n", ip.x, ip.y);
        double d = distance(p1, ip);
        printf("Distance from point p1 to intersection point: %lf\n", d);
    }

    return 0;
}