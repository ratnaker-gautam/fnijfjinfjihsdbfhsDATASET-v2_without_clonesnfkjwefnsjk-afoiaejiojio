//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate area of a circle
float circle_area(float radius) {
    return PI * radius * radius;
}

// Function to calculate perimeter of a circle
float circle_perimeter(float radius) {
    return 2 * PI * radius;
}

// Function to calculate area of a rectangle
float rectangle_area(float width, float height) {
    return width * height;
}

// Function to calculate perimeter of a rectangle
float rectangle_perimeter(float width, float height) {
    return 2 * (width + height);
}

// Function to calculate area of a triangle
float triangle_area(float base, float height) {
    return 0.5 * base * height;
}

// Function to calculate perimeter of a triangle
float triangle_perimeter(float base, float height) {
    return base + height;
}

// Function to calculate volume of a cube
float cube_volume(float side) {
    return side * side * side;
}

// Function to calculate surface area of a cube
float cube_surface_area(float side) {
    return 6 * side * side;
}

// Function to calculate volume of a sphere
float sphere_volume(float radius) {
    return (4.0 / 3.0) * PI * radius * radius * radius;
}

// Function to calculate surface area of a sphere
float sphere_surface_area(float radius) {
    return 4 * PI * radius * radius;
}

int main() {
    // Test the functions
    float radius = 5.0;
    float side = 3.0;
    float width = 10.0;
    float height = 8.0;
    float base = 6.0;
    float height1 = 10.0;

    printf("Circle area: %f\n", circle_area(radius));
    printf("Circle perimeter: %f\n", circle_perimeter(radius));

    printf("Rectangle area: %f\n", rectangle_area(width, height));
    printf("Rectangle perimeter: %f\n", rectangle_perimeter(width, height));

    printf("Triangle area: %f\n", triangle_area(base, height1));
    printf("Triangle perimeter: %f\n", triangle_perimeter(base, height1));

    printf("Cube volume: %f\n", cube_volume(side));
    printf("Cube surface area: %f\n", cube_surface_area(side));

    printf("Sphere volume: %f\n", sphere_volume(radius));
    printf("Sphere surface area: %f\n", sphere_surface_area(radius));

    return 0;
}