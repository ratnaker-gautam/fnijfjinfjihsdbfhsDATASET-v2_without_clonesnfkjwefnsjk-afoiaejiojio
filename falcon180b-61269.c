//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: Cryptic
#include <stdio.h>

// Function to calculate the area of a circle
float circle_area(float radius) {
    return 3.14159 * radius * radius;
}

// Function to calculate the perimeter of a circle
float circle_perimeter(float radius) {
    return 2 * 3.14159 * radius;
}

// Function to calculate the area of a rectangle
float rectangle_area(float length, float width) {
    return length * width;
}

// Function to calculate the perimeter of a rectangle
float rectangle_perimeter(float length, float width) {
    return 2 * (length + width);
}

// Function to calculate the area of a triangle
float triangle_area(float base, float height) {
    return 0.5 * base * height;
}

// Function to calculate the perimeter of a triangle
float triangle_perimeter(float base, float height, float side1, float side2) {
    return base + side1 + side2 + height;
}

int main() {

    // Example usage of circle functions
    float circle_radius = 5.0;
    float circle_area_result = circle_area(circle_radius);
    float circle_perimeter_result = circle_perimeter(circle_radius);
    printf("Circle with radius %f has an area of %f and a perimeter of %f\n", circle_radius, circle_area_result, circle_perimeter_result);

    // Example usage of rectangle functions
    float rectangle_length = 10.0;
    float rectangle_width = 5.0;
    float rectangle_area_result = rectangle_area(rectangle_length, rectangle_width);
    float rectangle_perimeter_result = rectangle_perimeter(rectangle_length, rectangle_width);
    printf("Rectangle with length %f and width %f has an area of %f and a perimeter of %f\n", rectangle_length, rectangle_width, rectangle_area_result, rectangle_perimeter_result);

    // Example usage of triangle functions
    float triangle_base = 10.0;
    float triangle_height = 5.0;
    float triangle_side1 = 6.0;
    float triangle_side2 = 8.0;
    float triangle_area_result = triangle_area(triangle_base, triangle_height);
    float triangle_perimeter_result = triangle_perimeter(triangle_base, triangle_height, triangle_side1, triangle_side2);
    printf("Triangle with base %f, height %f, side1 %f and side2 %f has an area of %f and a perimeter of %f\n", triangle_base, triangle_height, triangle_side1, triangle_side2, triangle_area_result, triangle_perimeter_result);

    return 0;
}