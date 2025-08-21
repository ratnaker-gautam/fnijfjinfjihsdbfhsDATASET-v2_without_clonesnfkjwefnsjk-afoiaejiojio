//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

void print_point(Point p) {
    printf("(%lf, %lf)\n", p.x, p.y);
}

double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

double angle(Point p1, Point p2, Point p3) {
    double a = distance(p1, p2);
    double b = distance(p2, p3);
    double c = distance(p1, p3);
    double s = (a + b + c) / 2;
    return acos((s * s - a * a - b * b - c * c) / (2 * s * a)) * (180 / PI);
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {1, 0};
    Point p3 = {0, 1};
    Point p4 = {0, 0.5};

    printf("Distance between p1 and p2: ");
    print_point(p1);
    print_point(p2);
    printf("%.2lf\n", distance(p1, p2));

    printf("Angle between p1, p2, and p3: ");
    print_point(p1);
    print_point(p2);
    print_point(p3);
    printf("%.2lf degrees\n", angle(p1, p2, p3));

    printf("Distance between p1 and p4: ");
    print_point(p1);
    print_point(p4);
    printf("%.2lf\n", distance(p1, p4));

    return 0;
}