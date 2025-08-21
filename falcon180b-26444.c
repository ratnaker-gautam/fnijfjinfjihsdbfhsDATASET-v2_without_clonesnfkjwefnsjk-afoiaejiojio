//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: enthusiastic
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

double distance(struct Point a, struct Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double angle(struct Point a, struct Point b, struct Point c) {
    double ab = distance(a, b);
    double bc = distance(b, c);
    double ac = distance(a, c);

    double angle = acos((pow(ab, 2) + pow(bc, 2) - pow(ac, 2)) / (2 * ab * bc));

    return angle;
}

double area(struct Circle circle) {
    return PI * pow(circle.radius, 2);
}

double perimeter(struct Circle circle) {
    return 2 * PI * circle.radius;
}

int main() {
    struct Point p1, p2, p3;
    struct Line l1, l2;
    struct Circle c1;

    p1.x = 0;
    p1.y = 0;
    p2.x = 3;
    p2.y = 4;
    p3.x = 6;
    p3.y = 0;

    l1.start = p1;
    l1.end = p2;

    l2.start = p2;
    l2.end = p3;

    c1.center = p2;
    c1.radius = 4.5;

    printf("Distance between p1 and p2: %.2lf\n", distance(p1, p2));
    printf("Angle between p1, p2 and p3: %.2lf\n", angle(p1, p2, p3));
    printf("Area of circle with center at p2 and radius 4.5: %.2lf\n", area(c1));
    printf("Perimeter of circle with center at p2 and radius 4.5: %.2lf\n", perimeter(c1));

    return 0;
}