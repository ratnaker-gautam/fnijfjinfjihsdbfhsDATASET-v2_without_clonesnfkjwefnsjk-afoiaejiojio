//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

struct point {
    double x;
    double y;
};

struct line {
    struct point p1;
    struct point p2;
};

struct triangle {
    struct point p1;
    struct point p2;
    struct point p3;
};

struct circle {
    struct point center;
    double radius;
};

double distance(struct point p1, struct point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

double get_angle(struct point p1, struct point p2, struct point p3) {
    double angle = acos((pow(distance(p1, p2), 2) + pow(distance(p2, p3), 2) - pow(distance(p1, p3), 2)) / (2 * distance(p1, p2) * distance(p2, p3)));
    return angle * (180 / PI);
}

double get_area(struct triangle t) {
    double a = distance(t.p1, t.p2);
    double b = distance(t.p2, t.p3);
    double c = distance(t.p3, t.p1);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

double get_circumference(struct circle c) {
    return 2 * PI * c.radius;
}

int main() {
    struct point p1 = {0, 0};
    struct point p2 = {3, 4};
    struct point p3 = {6, 0};
    struct triangle t = {p1, p2, p3};
    struct circle c = {p1, 5};
    printf("Distance between p1 and p2: %lf\n", distance(p1, p2));
    printf("Angle between p1, p2 and p3: %lf degrees\n", get_angle(p1, p2, p3));
    printf("Area of triangle: %lf\n", get_area(t));
    printf("Circumference of circle: %lf\n", get_circumference(c));
    return 0;
}