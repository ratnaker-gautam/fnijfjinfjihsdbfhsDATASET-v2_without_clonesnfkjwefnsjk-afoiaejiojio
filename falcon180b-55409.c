//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate the area of a circle
double area_circle(double radius) {
    return PI * radius * radius;
}

// Function to calculate the perimeter of a circle
double perimeter_circle(double radius) {
    return 2 * PI * radius;
}

// Function to calculate the area of a rectangle
double area_rectangle(double length, double width) {
    return length * width;
}

// Function to calculate the perimeter of a rectangle
double perimeter_rectangle(double length, double width) {
    return 2 * (length + width);
}

// Function to calculate the area of a triangle
double area_triangle(double base, double height) {
    return 0.5 * base * height;
}

// Function to calculate the perimeter of a triangle
double perimeter_triangle(double base, double height) {
    return base + 2 * sqrt(pow(base, 2) + pow(height, 2));
}

int main() {
    double radius, length, width, base, height;
    char shape;

    // Get user input for shape and dimensions
    printf("Enter the shape (circle/rectangle/triangle): ");
    scanf("%c", &shape);
    printf("Enter the radius/length/base: ");
    scanf("%lf", &radius);
    printf("Enter the width/height: ");
    scanf("%lf", &width);
    if (shape == 't' || shape == 'T') {
        printf("Enter the height: ");
        scanf("%lf", &height);
    }

    // Calculate area and perimeter based on shape
    switch (shape) {
        case 'c':
        case 'C':
            printf("Area: %lf\n", area_circle(radius));
            printf("Perimeter: %lf\n", perimeter_circle(radius));
            break;
        case 'r':
        case 'R':
            printf("Area: %lf\n", area_rectangle(length, width));
            printf("Perimeter: %lf\n", perimeter_rectangle(length, width));
            break;
        case 't':
        case 'T':
            printf("Area: %lf\n", area_triangle(base, height));
            printf("Perimeter: %lf\n", perimeter_triangle(base, height));
            break;
        default:
            printf("Invalid shape entered.\n");
    }

    return 0;
}