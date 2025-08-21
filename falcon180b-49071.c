//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: peaceful
#include <stdio.h>
#include <math.h>

// Function to calculate the area of a triangle using its base and height
double triangle_area(double base, double height) {
    return 0.5 * base * height;
}

// Function to calculate the perimeter of a triangle using its sides
double triangle_perimeter(double a, double b, double c) {
    return a + b + c;
}

// Function to calculate the area of a circle using its radius
double circle_area(double radius) {
    return M_PI * radius * radius;
}

// Function to calculate the perimeter of a circle using its radius
double circle_perimeter(double radius) {
    return 2 * M_PI * radius;
}

// Function to calculate the area of a rectangle using its length and width
double rectangle_area(double length, double width) {
    return length * width;
}

// Function to calculate the perimeter of a rectangle using its sides
double rectangle_perimeter(double length, double width) {
    return 2 * (length + width);
}

int main() {
    // Example usage of the functions
    double triangle_base = 5.0;
    double triangle_height = 7.0;
    double triangle_area_result = triangle_area(triangle_base, triangle_height);
    printf("Triangle area: %.2f\n", triangle_area_result);

    double triangle_side_a = 3.0;
    double triangle_side_b = 4.0;
    double triangle_side_c = 5.0;
    double triangle_perimeter_result = triangle_perimeter(triangle_side_a, triangle_side_b, triangle_side_c);
    printf("Triangle perimeter: %.2f\n", triangle_perimeter_result);

    double circle_radius = 2.5;
    double circle_area_result = circle_area(circle_radius);
    printf("Circle area: %.2f\n", circle_area_result);

    double circle_radius_perimeter = 5.0;
    double circle_perimeter_result = circle_perimeter(circle_radius_perimeter);
    printf("Circle perimeter: %.2f\n", circle_perimeter_result);

    double rectangle_length = 6.0;
    double rectangle_width = 8.0;
    double rectangle_area_result = rectangle_area(rectangle_length, rectangle_width);
    printf("Rectangle area: %.2f\n", rectangle_area_result);

    double rectangle_side_a = 10.0;
    double rectangle_side_b = 12.0;
    double rectangle_perimeter_result_2 = rectangle_perimeter(rectangle_side_a, rectangle_side_b);
    printf("Rectangle perimeter: %.2f\n", rectangle_perimeter_result_2);

    return 0;
}