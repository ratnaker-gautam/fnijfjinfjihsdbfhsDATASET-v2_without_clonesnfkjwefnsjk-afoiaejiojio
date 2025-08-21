//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: modular
#include <stdio.h>
#include <math.h>

// Function to calculate the area of a triangle
double triangle_area(double base, double height) {
    return 0.5 * base * height;
}

// Function to calculate the perimeter of a rectangle
double rectangle_perimeter(double width, double height) {
    return 2 * (width + height);
}

// Function to calculate the area of a rectangle
double rectangle_area(double width, double height) {
    return width * height;
}

// Function to calculate the area of a circle
double circle_area(double radius) {
    return M_PI * radius * radius;
}

// Function to calculate the circumference of a circle
double circle_circumference(double radius) {
    return 2 * M_PI * radius;
}

int main() {
    // Sample inputs
    double triangle_base = 10.0;
    double triangle_height = 5.0;
    double rectangle_width = 15.0;
    double rectangle_height = 20.0;
    double circle_radius = 8.0;

    // Calculate area and perimeter of a triangle
    double triangle_area_result = triangle_area(triangle_base, triangle_height);
    double triangle_perimeter_result = 2 * (triangle_base + triangle_height);
    printf("Triangle: Base = %.2f, Height = %.2f\n", triangle_base, triangle_height);
    printf("Area = %.2f, Perimeter = %.2f\n", triangle_area_result, triangle_perimeter_result);

    // Calculate area and perimeter of a rectangle
    double rectangle_area_result = rectangle_area(rectangle_width, rectangle_height);
    double rectangle_perimeter_result = rectangle_perimeter(rectangle_width, rectangle_height);
    printf("\nRectangle: Width = %.2f, Height = %.2f\n", rectangle_width, rectangle_height);
    printf("Area = %.2f, Perimeter = %.2f\n", rectangle_area_result, rectangle_perimeter_result);

    // Calculate area and circumference of a circle
    double circle_area_result = circle_area(circle_radius);
    double circle_circumference_result = circle_circumference(circle_radius);
    printf("\nCircle: Radius = %.2f\n", circle_radius);
    printf("Area = %.2f, Circumference = %.2f\n", circle_area_result, circle_circumference_result);

    return 0;
}