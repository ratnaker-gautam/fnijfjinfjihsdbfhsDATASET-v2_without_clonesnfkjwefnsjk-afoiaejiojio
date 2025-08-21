//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct Point {
    double x;
    double y;
};

struct Line {
    struct Point start;
    struct Point end;
};

struct Circle {
    struct Point center;
    double radius;
};

void print_point(struct Point p) {
    printf("(%lf, %lf)\n", p.x, p.y);
}

void print_line(struct Line l) {
    printf("Line from ");
    print_point(l.start);
    printf(" to ");
    print_point(l.end);
    printf("\n");
}

void print_circle(struct Circle c) {
    printf("Circle with center ");
    print_point(c.center);
    printf(" and radius %lf\n", c.radius);
}

double distance(struct Point a, struct Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double line_length(struct Line l) {
    return distance(l.start, l.end);
}

double circle_area(struct Circle c) {
    return PI * pow(c.radius, 2);
}

double circle_circumference(struct Circle c) {
    return 2 * PI * c.radius;
}

int main() {
    struct Point p1, p2;
    struct Line l;
    struct Circle c;

    // Example usage
    p1.x = 0;
    p1.y = 0;
    p2.x = 3;
    p2.y = 4;
    l.start = p1;
    l.end = p2;
    c.center.x = 2;
    c.center.y = 2;
    c.radius = 1.5;

    printf("Point 1: ");
    print_point(p1);
    printf("Point 2: ");
    print_point(p2);

    printf("Line length: %lf\n", line_length(l));

    printf("Circle area: %lf\n", circle_area(c));
    printf("Circle circumference: %lf\n", circle_circumference(c));

    return 0;
}