//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point p1, p2, p3;
} Triangle;

Triangle create_triangle(Point p1, Point p2, Point p3) {
    Triangle t;
    t.p1 = p1;
    t.p2 = p2;
    t.p3 = p3;
    return t;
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

double perimeter(Triangle t) {
    double a = distance(t.p1, t.p2);
    double b = distance(t.p2, t.p3);
    double c = distance(t.p3, t.p1);
    return a + b + c;
}

int main() {
    Point p1, p2, p3;
    printf("Enter the coordinates of the first point: ");
    scanf("%lf %lf", &p1.x, &p1.y);
    printf("Enter the coordinates of the second point: ");
    scanf("%lf %lf", &p2.x, &p2.y);
    printf("Enter the coordinates of the third point: ");
    scanf("%lf %lf", &p3.x, &p3.y);

    Triangle t = create_triangle(p1, p2, p3);

    printf("The area of the triangle is: %lf\n", area(t));
    printf("The perimeter of the triangle is: %lf\n", perimeter(t));

    return 0;
}