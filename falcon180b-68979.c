//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

void calculate_circle(double radius) {
    double area = PI * radius * radius;
    double perimeter = 2 * PI * radius;

    printf("For a circle with radius %.2f:\n", radius);
    printf("Area: %.2f\n", area);
    printf("Perimeter: %.2f\n\n", perimeter);
}

void calculate_triangle(double base, double height) {
    double area = 0.5 * base * height;
    double perimeter = base + 2 * sqrt(pow(base, 2) + pow(height, 2));

    printf("For a triangle with base %.2f and height %.2f:\n", base, height);
    printf("Area: %.2f\n", area);
    printf("Perimeter: %.2f\n\n", perimeter);
}

void calculate_rectangle(double width, double height) {
    double area = width * height;
    double perimeter = 2 * (width + height);

    printf("For a rectangle with width %.2f and height %.2f:\n", width, height);
    printf("Area: %.2f\n", area);
    printf("Perimeter: %.2f\n\n", perimeter);
}

int main() {
    double radius, base, width, height;

    printf("Enter the radius of a circle: ");
    scanf("%lf", &radius);
    calculate_circle(radius);

    printf("Enter the base and height of a triangle: ");
    scanf("%lf %lf", &base, &height);
    calculate_triangle(base, height);

    printf("Enter the width and height of a rectangle: ");
    scanf("%lf %lf", &width, &height);
    calculate_rectangle(width, height);

    return 0;
}