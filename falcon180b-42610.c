//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point p1;
    Point p2;
    Point p3;
} Triangle;

void print_point(Point p) {
    printf("(%lf, %lf)\n", p.x, p.y);
}

void print_triangle(Triangle t) {
    print_point(t.p1);
    print_point(t.p2);
    print_point(t.p3);
}

double distance(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx * dx + dy * dy);
}

double area(Triangle t) {
    double a = distance(t.p1, t.p2);
    double b = distance(t.p2, t.p3);
    double c = distance(t.p3, t.p1);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

int is_equilateral(Triangle t) {
    double a = distance(t.p1, t.p2);
    double b = distance(t.p2, t.p3);
    double c = distance(t.p3, t.p1);
    return (a == b && b == c);
}

int is_right(Triangle t) {
    double a = distance(t.p1, t.p2);
    double b = distance(t.p2, t.p3);
    double c = distance(t.p3, t.p1);
    return (a * a + b * b == c * c || b * b + c * c == a * a);
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {1, 0};
    Point p3 = {0, 1};

    Triangle t1 = {p1, p2, p3};
    print_triangle(t1);
    printf("Area: %lf\n", area(t1));
    printf("Is Equilateral? %s\n", is_equilateral(t1)? "Yes" : "No");
    printf("Is Right? %s\n", is_right(t1)? "Yes" : "No");

    Point p4 = {1, 1};
    Point p5 = {1.5, 0.5};
    Point p6 = {0.5, 1.5};

    Triangle t2 = {p4, p5, p6};
    print_triangle(t2);
    printf("Area: %lf\n", area(t2));
    printf("Is Equilateral? %s\n", is_equilateral(t2)? "Yes" : "No");
    printf("Is Right? %s\n", is_right(t2)? "Yes" : "No");

    return 0;
}