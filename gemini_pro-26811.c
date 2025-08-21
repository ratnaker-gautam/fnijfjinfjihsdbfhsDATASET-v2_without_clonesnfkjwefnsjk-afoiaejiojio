//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Define a line segment in 2D space
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Define a triangle in 2D space
typedef struct {
    Point p1;
    Point p2;
    Point p3;
} Triangle;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

// Function to check if a point is inside a triangle
int is_inside_triangle(Triangle triangle, Point point) {
    // Calculate the area of the triangle
    double area = 0.5 * fabs((triangle.p1.x * (triangle.p2.y - triangle.p3.y) +
                                triangle.p2.x * (triangle.p3.y - triangle.p1.y) +
                                triangle.p3.x * (triangle.p1.y - triangle.p2.y)));

    // Calculate the area of the three sub-triangles formed by the point and the triangle's vertices
    double area1 = 0.5 * fabs((point.x * (triangle.p2.y - triangle.p3.y) +
                                triangle.p2.x * (triangle.p3.y - point.y) +
                                triangle.p3.x * (point.y - triangle.p2.y)));
    double area2 = 0.5 * fabs((triangle.p1.x * (point.y - triangle.p3.y) +
                                point.x * (triangle.p3.y - triangle.p1.y) +
                                triangle.p3.x * (triangle.p1.y - point.y)));
    double area3 = 0.5 * fabs((triangle.p1.x * (triangle.p2.y - point.y) +
                                triangle.p2.x * (point.y - triangle.p1.y) +
                                point.x * (triangle.p1.y - triangle.p2.y)));

    // Check if the sum of the areas of the three sub-triangles is equal to the area of the triangle
    return fabs(area - (area1 + area2 + area3)) < 1e-6;
}

// Test the functions
int main() {
    // Define a triangle
    Triangle triangle = {{0, 0}, {1, 0}, {0, 1}};

    // Define a point
    Point point = {0.5, 0.5};

    // Check if the point is inside the triangle
    if (is_inside_triangle(triangle, point)) {
        printf("The point is inside the triangle\n");
    } else {
        printf("The point is outside the triangle\n");
    }

    return 0;
}