//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point a;
    Point b;
    Point c;
} Triangle;

void print_point(Point p) {
    printf("(%lf, %lf)\n", p.x, p.y);
}

void print_triangle(Triangle t) {
    print_point(t.a);
    print_point(t.b);
    print_point(t.c);
}

double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

double area(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

double perimeter(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    return a + b + c;
}

int is_equilateral(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    return fabs(a - b) < 0.0001 && fabs(b - c) < 0.0001;
}

int is_right_angled(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    double s = (a + b + c) / 2;
    return fabs(a * a + b * b - c * c) < 0.0001 ||
           fabs(b * b + c * c - a * a) < 0.0001 ||
           fabs(c * c + a * a - b * b) < 0.0001;
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {3, 4};
    Point p3 = {6, 0};
    Triangle t = {p1, p2, p3};

    printf("Points:\n");
    print_point(p1);
    print_point(p2);
    print_point(p3);

    printf("\nTriangle:\n");
    print_triangle(t);

    printf("\nArea: %lf\n", area(t));
    printf("Perimeter: %lf\n", perimeter(t));

    if (is_equilateral(t)) {
        printf("The triangle is equilateral.\n");
    } else {
        printf("The triangle is not equilateral.\n");
    }

    if (is_right_angled(t)) {
        printf("The triangle is right-angled.\n");
    } else {
        printf("The triangle is not right-angled.\n");
    }

    return 0;
}