//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: invasive
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point a, b, c;
} Triangle;

Triangle create_triangle(Point p1, Point p2, Point p3) {
    Triangle t;

    t.a = p1;
    t.b = p2;
    t.c = p3;

    return t;
}

double distance(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;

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

void print_triangle(Triangle t) {
    printf("Triangle: \n");
    printf("Points: \n");

    for (int i = 0; i < 3; i++) {
        printf("(%f, %f)\n", t.a.x, t.a.y);
    }
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {3, 4};
    Point p3 = {6, 0};

    Triangle t = create_triangle(p1, p2, p3);

    printf("Area of Triangle: %f\n", area(t));
    printf("Perimeter of Triangle: %f\n", perimeter(t));

    print_triangle(t);

    return 0;
}