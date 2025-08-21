//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: immersive
#include <stdio.h>
#include <math.h>

typedef struct {
    int x, y;
} Point;

void print_point(Point p) {
    printf("(%d, %d)\n", p.x, p.y);
}

double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

double area(Point p1, Point p2, Point p3) {
    double a = distance(p1, p2);
    double b = distance(p2, p3);
    double c = distance(p3, p1);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

double perimeter(Point p1, Point p2, Point p3) {
    double a = distance(p1, p2);
    double b = distance(p2, p3);
    double c = distance(p3, p1);
    return a + b + c;
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {3, 4};
    Point p3 = {6, 8};
    Point p4 = {9, 0};

    printf("Distance between p1 and p2: ");
    print_point(p1);
    print_point(p2);
    printf("%.2f\n", distance(p1, p2));

    printf("Area of triangle p1-p2-p3: ");
    print_point(p1);
    print_point(p2);
    print_point(p3);
    printf("%.2f\n", area(p1, p2, p3));

    printf("Perimeter of triangle p1-p2-p3: ");
    print_point(p1);
    print_point(p2);
    print_point(p3);
    printf("%.2f\n", perimeter(p1, p2, p3));

    printf("Distance between p1 and p4: ");
    print_point(p1);
    print_point(p4);
    printf("%.2f\n", distance(p1, p4));

    return 0;
}