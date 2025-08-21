//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: peaceful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

void create_circle(Circle *circle, double x, double y, double radius) {
    circle->center.x = x;
    circle->center.y = y;
    circle->radius = radius;
}

void print_circle(Circle circle) {
    printf("Circle: ");
    printf("Center: (%.2f, %.2f)\n", circle.center.x, circle.center.y);
    printf("Radius: %.2f\n", circle.radius);
}

void calculate_area(Circle circle) {
    double area = PI * circle.radius * circle.radius;
    printf("Area: %.2f\n", area);
}

void calculate_circumference(Circle circle) {
    double circumference = 2 * PI * circle.radius;
    printf("Circumference: %.2f\n", circumference);
}

void calculate_diameter(Circle circle) {
    double diameter = 2 * circle.radius;
    printf("Diameter: %.2f\n", diameter);
}

int main() {
    Circle circle;
    create_circle(&circle, 0, 0, 5);
    print_circle(circle);
    calculate_area(circle);
    calculate_circumference(circle);
    calculate_diameter(circle);
    return 0;
}