//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: expert-level
#include <stdio.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double area(Point a, Point b, Point c) {
    double ab = distance(a, b);
    double bc = distance(b, c);
    double ca = distance(c, a);

    double s = (ab + bc + ca) / 2;
    return sqrt(s * (s - ab) * (s - bc) * (s - ca));
}

double perimeter(Point a, Point b, Point c) {
    double ab = distance(a, b);
    double bc = distance(b, c);
    double ca = distance(c, a);

    return ab + bc + ca;
}

void print_points(Point p1, Point p2, Point p3) {
    printf("(%lf, %lf)\n", p1.x, p1.y);
    printf("(%lf, %lf)\n", p2.x, p2.y);
    printf("(%lf, %lf)\n", p3.x, p3.y);
}

void main() {
    Point p1, p2, p3;

    printf("Enter coordinates of first point: ");
    scanf("%lf %lf", &p1.x, &p1.y);

    printf("Enter coordinates of second point: ");
    scanf("%lf %lf", &p2.x, &p2.y);

    printf("Enter coordinates of third point: ");
    scanf("%lf %lf", &p3.x, &p3.y);

    double distance_abc = distance(p1, p2);
    double perimeter_abc = perimeter(p1, p2, p3);
    double area_abc = area(p1, p2, p3);

    printf("Distance between A and B: %lf\n", distance_abc);
    printf("Perimeter of triangle ABC: %lf\n", perimeter_abc);
    printf("Area of triangle ABC: %lf\n", area_abc);

    print_points(p1, p2, p3);
}